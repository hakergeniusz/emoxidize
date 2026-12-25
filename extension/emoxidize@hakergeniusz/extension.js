// Emoxidize Paste Bridge — GNOME Shell extension (ESM, GNOME 45+).
//
// Owns the well-known bus name io.github.hakergeniusz.Emoxidize.Extension and
// exposes a single method Paste(s text). The picker calls it when
// "paste-on-select" is enabled; the extension stores `text` in Mutter's global
// clipboard (so it survives the picker exiting) and injects Ctrl+V into the
// focused window via Clutter's virtual keyboard. If the picker still has
// keyboard focus (it hides itself right before calling Paste), the injection
// is deferred until focus returns to a real target window.

import GLib from 'gi://GLib';
import Gio from 'gi://Gio';
import St from 'gi://St';
import Clutter from 'gi://Clutter';

// The Extension base class moved between the shell's gresource trees in
// GNOME 49; try the current location first, then the pre-49 one.
let Extension;
try {
    ({Extension} = await import('resource:///org/gnome/shell/extensions/extension.js'));
} catch {
    ({Extension} = await import('resource:///org/gnome/Shell/Extensions/js/extensions.js'));
}

const BUS_NAME = 'io.github.hakergeniusz.Emoxidize.Extension';
const OBJECT_PATH = '/io/github/hakergeniusz/Emoxidize';

const IFACE_XML = `
<node>
  <interface name="io.github.hakergeniusz.Emoxidize.Extension">
    <method name="Paste">
      <arg type="s" direction="in" name="text"/>
    </method>
  </interface>
</node>`;

export default class EmoxidizePasteBridge extends Extension {
    enable() {
        this._nodeInfo = Gio.DBusNodeInfo.new_for_xml(IFACE_XML);
        this._interface = this._nodeInfo.lookup_interface(BUS_NAME);
        this._retries = 0;
        this._timeoutIds = [];

        this._ownerId = Gio.DBus.session.own_name(
            BUS_NAME,
            Gio.BusNameOwnerFlags.NONE,
            null,
            (_conn, name) => {
                log(`[${this.metadata.uuid}] lost bus name ${name}`);
            }
        );

        // GJS requires all five arguments (path, interface, method callback,
        // get-property callback, set-property callback). Omitting the last one
        // throws a TypeError and leaves the extension in the ERROR state while
        // the bus name is already owned — the picker then thinks Paste works.
        this._regId = Gio.DBus.session.register_object(
            OBJECT_PATH,
            this._interface,
            (_conn, _sender, _path, _iface, method, params, invocation) => {
                if (method !== 'Paste') {
                    invocation.return_dbus_error(
                        'org.freedesktop.DBus.Error.UnknownMethod',
                        `Unknown method: ${method}`
                    );
                    return;
                }
                try {
                    // `params` is a GLib.Variant tuple `(s)`, not a JS array.
                    const [text] = params.deepUnpack();
                    if (typeof text !== 'string') {
                        throw new Error('Paste expects a string argument');
                    }
                    this._paste(text);
                    // Complete the call so the picker can tell a committed
                    // clipboard write from a timeout (which triggers its own
                    // fallback).
                    invocation.return_value(new GLib.Variant('()', []));
                } catch (e) {
                    logError(e, `[${this.metadata.uuid}] Paste failed`);
                    invocation.return_dbus_error(
                        'io.github.hakergeniusz.Emoxidize.Error',
                        e.message ?? 'Paste failed'
                    );
                }
            },
            null,
            null
        );

        // Virtual input devices are not available on every backend/session.
        // Keep the bridge (and its clipboard fallback) alive if one cannot be
        // created: only Ctrl+V injection should be disabled.
        // Clutter.get_default_backend() is gone in recent shells (GNOME 51),
        // so prefer the backend of the shell's own stage; the legacy call is
        // kept as a fallback for older versions.
        try {
            const backend =
                global.stage?.context?.get_backend?.() ??
                Clutter.get_default_backend?.();
            this._keyboard =
                backend
                    ?.get_default_seat()
                    ?.create_virtual_device(
                        Clutter.InputDeviceType.KEYBOARD_DEVICE
                    ) ?? null;
        } catch (e) {
            this._keyboard = null;
            logError(e, `[${this.metadata.uuid}] virtual keyboard unavailable`);
        }
    }

    disable() {
        for (const id of this._timeoutIds.splice(0)) {
            GLib.source_remove(id);
        }
        if (this._regId !== undefined) {
            Gio.DBus.session.unregister_object(this._regId);
            this._regId = undefined;
        }
        if (this._ownerId !== undefined) {
            Gio.DBus.session.unown_name(this._ownerId);
            this._ownerId = undefined;
        }
        this._keyboard = null;
        this._interface = null;
        this._nodeInfo = null;
    }

    _paste(text) {
        // Propagate clipboard errors to the D-Bus caller; the invocation
        // callback turns them into a D-Bus error reply.
        St.Clipboard.get_default().set(St.ClipboardType.CLIPBOARD, text);
        this._retries = 0;
        this._pasteWhenPickerGone();
    }

    _pasteWhenPickerGone() {
        if (!this._pickerHasFocus()) {
            this._injectSafely();
            return;
        }
        if (this._retries >= 5) {
            // Focus never came back; paste anyway.
            this._injectSafely();
            return;
        }
        this._retries += 1;
        const id = GLib.timeout_add(GLib.PRIORITY_DEFAULT, 120, () => {
            this._pasteWhenPickerGone();
            return GLib.SOURCE_REMOVE;
        });
        this._timeoutIds.push(id);
    }

    _pickerHasFocus() {
        const win = global.display.get_focus_window();
        if (!win) {
            return false;
        }
        const wmClass = win.get_wm_class();
        return typeof wmClass === 'string' && /emoxidize/i.test(wmClass);
    }

    _injectSafely() {
        // Deferred injection cannot propagate to the original D-Bus call,
        // so log its errors instead of aborting the timeout callback.
        try {
            this._injectCtrlV();
        } catch (e) {
            logError(e, `[${this.metadata.uuid}] Ctrl+V injection failed`);
        }
    }

    _injectCtrlV() {
        if (!this._keyboard) {
            return;
        }
        const time = Clutter.get_current_event_time();
        this._keyboard.notify_keyval(time, Clutter.KEY_Control_L, Clutter.KeyState.PRESSED);
        this._keyboard.notify_keyval(time, Clutter.KEY_v, Clutter.KeyState.PRESSED);
        this._keyboard.notify_keyval(time, Clutter.KEY_v, Clutter.KeyState.RELEASED);
        this._keyboard.notify_keyval(time, Clutter.KEY_Control_L, Clutter.KeyState.RELEASED);
    }
}
