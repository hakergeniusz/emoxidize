/* Headerless C23 shim for Emoxidize: GTK4/Libadwaita gaps, Gio.Settings,
 * D-Bus paste bridge, Gdk clipboard, and pull-mode event emission.
 * Events go into the shared blood-gtk/gobject event queue; all application
 * decisions live in Blood. */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char *strdup(const char *s);

typedef void *gpointer;
typedef const void *gconstpointer;
typedef char gchar;
typedef int gboolean;
typedef int gint;
typedef unsigned int guint;
typedef uint32_t guint32;
typedef unsigned long gsize;

static gboolean on_close_request(gpointer win, gpointer user_data);
static void on_dropdown_changed(gpointer dd, gpointer pspec, gpointer user_data);
typedef void (*GCallback)(void);
typedef void (*GDestroyNotify)(gpointer);
typedef void (*GAsyncReadyCallback)(gpointer, gpointer, gpointer);
typedef struct { uint32_t domain; int32_t code; char *message; } GError;

extern void blood_gobj_push_event(uint32_t kind, uint32_t slot, int64_t a, int64_t b,
                                  const char *text_ptr, size_t text_len);
extern void blood_gobj_push_event_cstr(uint32_t kind, uint32_t slot, int64_t a, int64_t b,
                                       const char *cstr);

/* GLib / GObject */
extern gpointer g_object_ref(gpointer object);
extern gpointer g_object_ref_sink(gpointer object);
extern void g_object_unref(gpointer object);
extern void g_object_set(gpointer object, const char *first_property_name, ...);
extern unsigned long g_signal_connect_data(gpointer instance, const char *detailed_signal,
    GCallback c_handler, gpointer data, GDestroyNotify destroy_data, int connect_flags);
extern void g_free(gpointer mem);
extern void g_error_free(GError *error);
extern gboolean g_main_context_iteration(gpointer context, gboolean may_block);
extern guint g_timeout_add_full(gint priority, guint interval, gpointer function,
    gpointer data, GDestroyNotify notify);
extern gboolean g_source_remove(guint tag);
extern unsigned long g_type_from_name(const char *name);
extern gpointer g_variant_new(const char *format_string, ...);
extern gpointer g_variant_new_strv(const char * const *strv, gsize length);
extern void g_variant_unref(gpointer value);
extern const char *g_variant_get_string(gpointer value, gsize *length);
extern int32_t g_variant_get_int32(gpointer value);
extern const char *g_variant_get_type_string(gpointer value);
extern char **g_strsplit(const char *string, const char *delimiter, int max_tokens);
extern void g_strfreev(char **str_array);

/* GApplication / GSettings / GIO / D-Bus */
extern gboolean gtk_init_check(int *argc, char ***argv);
extern void adw_init(void);
extern gpointer adw_application_new(const char *application_id, gint flags);
extern gboolean g_application_register(gpointer application, gpointer cancellable, GError **error);
extern void g_application_hold(gpointer application);
extern void g_application_activate(gpointer application);
extern void g_application_quit(gpointer application);
extern gboolean g_application_get_is_remote(gpointer application);
extern gpointer g_settings_new(const char *schema_id);
extern gboolean g_settings_get_boolean(gpointer settings, const char *key);
extern gboolean g_settings_set_boolean(gpointer settings, const char *key, gboolean value);
extern gint g_settings_get_int(gpointer settings, const char *key);
extern gboolean g_settings_set_int(gpointer settings, const char *key, gint value);
extern gpointer g_settings_get_value(gpointer settings, const char *key);
extern gboolean g_settings_set_value(gpointer settings, const char *key, gpointer value);
extern gboolean g_settings_set_enum(gpointer settings, const char *key, gint value);
extern char **g_settings_get_strv(gpointer settings, const char *key);
extern guint g_bus_watch_name(gint bus_type, const char *name, guint flags,
    gpointer appeared_cb, gpointer vanished_cb, gpointer user_data, GDestroyNotify free_func);
extern gpointer g_dbus_proxy_new(gpointer connection, guint flags, gpointer info,
    const char *name, const char *object_path, const char *interface_name,
    gpointer cancellable, GAsyncReadyCallback callback, gpointer user_data);
extern gpointer g_dbus_proxy_new_finish(gpointer connection, gpointer result, GError **error);
extern gpointer g_dbus_proxy_call_sync(gpointer proxy, const char *method_name,
    gpointer parameters, gint flags, gint timeout_msec, gpointer cancellable, GError **error);
extern gpointer g_bus_get_sync(gint bus_type, gpointer cancellable, GError **error);
extern void g_dbus_connection_call(gpointer connection, const char *name,
    const char *object_path, const char *interface_name, const char *method_name,
    gpointer parameters, gpointer reply_type, gint flags, gint timeout_msec,
    gpointer cancellable, GAsyncReadyCallback callback, gpointer user_data);
extern gpointer g_dbus_connection_call_finish(gpointer connection, gpointer result, GError **error);

/* GTK4 */
extern void gtk_widget_set_visible(gpointer w, gboolean visible);
extern gboolean gtk_widget_get_visible(gpointer w);
extern void gtk_widget_set_sensitive(gpointer w, gboolean sensitive);
extern void gtk_widget_add_css_class(gpointer w, const char *cls);
extern void gtk_widget_remove_css_class(gpointer w, const char *cls);
extern void gtk_widget_set_margin_top(gpointer w, gint m);
extern void gtk_widget_set_margin_bottom(gpointer w, gint m);
extern void gtk_widget_set_margin_start(gpointer w, gint m);
extern void gtk_widget_set_margin_end(gpointer w, gint m);
extern void gtk_widget_set_halign(gpointer w, gint a);
extern void gtk_widget_set_valign(gpointer w, gint a);
extern void gtk_widget_set_hexpand(gpointer w, gboolean e);
extern void gtk_widget_set_vexpand(gpointer w, gboolean e);
extern void gtk_widget_set_size_request(gpointer w, gint width, gint height);
extern void gtk_widget_set_tooltip_text(gpointer w, const char *text);
extern void gtk_widget_set_focusable(gpointer w, gboolean focusable);
extern gboolean gtk_widget_grab_focus(gpointer w);
extern gboolean gtk_widget_has_focus(gpointer w);
extern gpointer gtk_widget_get_first_child(gpointer w);
extern gpointer gtk_widget_get_next_sibling(gpointer w);
extern void gtk_widget_add_controller(gpointer w, gpointer controller);
extern void gtk_window_set_title(gpointer w, const char *title);
extern void gtk_window_set_default_size(gpointer w, gint width, gint height);
extern void gtk_window_set_child(gpointer w, gpointer child);
extern void gtk_window_set_titlebar(gpointer w, gpointer bar);
extern void gtk_window_set_transient_for(gpointer w, gpointer parent);
extern void gtk_window_set_modal(gpointer w, gboolean modal);
extern void gtk_window_set_hide_on_close(gpointer w, gboolean hide);
extern void gtk_window_present(gpointer w);
extern void gtk_window_close(gpointer w);
extern gpointer gtk_header_bar_new(void);
extern void gtk_header_bar_pack_start(gpointer bar, gpointer child);
extern void gtk_header_bar_pack_end(gpointer bar, gpointer child);
extern void gtk_header_bar_set_title_widget(gpointer bar, gpointer child);
extern void gtk_header_bar_set_show_title_buttons(gpointer bar, gboolean setting);
extern gpointer gtk_box_new(gint orientation, gint spacing);
extern void gtk_box_append(gpointer box, gpointer child);
extern void gtk_box_set_homogeneous(gpointer box, gboolean homogeneous);
extern gpointer gtk_label_new(const char *text);
extern void gtk_label_set_text(gpointer label, const char *text);
extern void gtk_label_set_xalign(gpointer label, float xalign);
extern void gtk_label_set_max_width_chars(gpointer label, gint n);
extern void gtk_label_set_ellipsize(gpointer label, gint mode);
extern gpointer gtk_button_new(void);
extern gpointer gtk_button_new_with_label(const char *label);
extern gpointer gtk_button_new_from_icon_name(const char *icon);
extern void gtk_button_set_child(gpointer button, gpointer child);
extern gpointer gtk_separator_new(gint orientation);
extern gpointer gtk_scrolled_window_new(void);
extern void gtk_scrolled_window_set_child(gpointer sw, gpointer child);
extern void gtk_scrolled_window_set_policy(gpointer sw, gint hp, gint vp);
extern gpointer gtk_search_entry_new(void);
extern void gtk_search_entry_set_placeholder_text(gpointer ed, const char *text);
extern void gtk_editable_set_text(gpointer ed, const char *text);
extern const char *gtk_editable_get_text(gpointer ed);
extern void gtk_editable_set_position(gpointer ed, gint pos);
extern gint gtk_editable_get_position(gpointer ed);
extern void gtk_editable_insert_text(gpointer ed, const char *text, gint len, gint *position);
extern gboolean gtk_editable_get_selection_bounds(gpointer ed, gint *start, gint *end);
extern void gtk_editable_delete_selection(gpointer ed);
extern gpointer gtk_entry_new(void);
extern gpointer gtk_link_button_new_with_label(const char *uri, const char *label);
extern gpointer gtk_flow_box_new(void);
extern void gtk_flow_box_set_selection_mode(gpointer flow, gint mode);
extern void gtk_flow_box_set_activate_on_single_click(gpointer flow, gboolean single);
extern void gtk_flow_box_set_column_spacing(gpointer flow, guint spacing);
extern void gtk_flow_box_set_row_spacing(gpointer flow, guint spacing);
extern void gtk_flow_box_set_min_children_per_line(gpointer flow, guint n);
extern void gtk_flow_box_set_max_children_per_line(gpointer flow, guint n);
extern void gtk_flow_box_append(gpointer flow, gpointer child);
extern void gtk_flow_box_remove(gpointer flow, gpointer child);
extern gpointer gtk_flow_box_child_get_child(gpointer child);
extern gpointer gtk_spin_button_new_with_range(double min, double max, double step);
extern void gtk_spin_button_set_value(gpointer spin, double value);
extern double gtk_spin_button_get_value(gpointer spin);
extern gpointer gtk_string_list_new(const char * const *strings);
extern gpointer gtk_property_expression_new(unsigned long type, gpointer parent, const char *property);
extern gpointer gtk_drop_down_new(gpointer model, gpointer expression);
extern void gtk_drop_down_set_selected(gpointer dd, guint pos);
extern guint gtk_drop_down_get_selected(gpointer dd);
extern gpointer gtk_event_controller_key_new(void);
extern void gtk_event_controller_set_propagation_phase(gpointer controller, gint phase);
extern guint32 gdk_keyval_to_unicode(guint32 keyval);
extern gpointer gdk_display_get_default(void);
extern gpointer gdk_display_get_clipboard(gpointer display);
extern void gdk_clipboard_set_text(gpointer clipboard, const char *text);
extern void gdk_clipboard_store_async(gpointer clipboard, gint io_priority, gpointer cancellable, GAsyncReadyCallback callback, gpointer user_data);
extern gboolean gdk_clipboard_store_finish(gpointer clipboard, gpointer result, GError **error);
extern void gdk_clipboard_read_text_async(gpointer clipboard, gpointer cancellable,
    GAsyncReadyCallback callback, gpointer user_data);
extern char *gdk_clipboard_read_text_finish(gpointer clipboard, gpointer result, GError **error);
extern gpointer gtk_css_provider_new(void);
extern gboolean gtk_css_provider_load_from_string(gpointer provider, const char *css);
extern void gtk_style_context_add_provider_for_display(gpointer display, gpointer provider, guint priority);

/* Libadwaita 1.x */
extern gpointer adw_application_window_new(gpointer app);
extern void adw_application_window_set_content(gpointer self, gpointer content);
extern void adw_window_set_content(gpointer self, gpointer content);
extern gpointer adw_window_new(void);
extern gpointer adw_preferences_group_new(void);
extern void adw_preferences_group_add(gpointer group, gpointer row);
extern void adw_preferences_row_set_title(gpointer row, const char *title);
extern gpointer adw_action_row_new(void);
extern void adw_action_row_set_subtitle(gpointer row, const char *subtitle);
extern void adw_action_row_add_suffix(gpointer row, gpointer child);
extern gpointer adw_switch_row_new(void);
extern gboolean adw_switch_row_get_active(gpointer row);
extern void adw_switch_row_set_active(gpointer row, gboolean active);
extern gpointer adw_about_window_new(void);
extern void adw_about_window_set_application_name(gpointer self, const char *name);
extern void adw_about_window_set_application_icon(gpointer self, const char *icon);
extern void adw_about_window_set_developer_name(gpointer self, const char *name);
extern void adw_about_window_set_version(gpointer self, const char *version);
extern void adw_about_window_set_release_notes_version(gpointer self, const char *version);
extern void adw_about_window_set_release_notes(gpointer self, const char *notes);
extern void adw_about_window_set_comments(gpointer self, const char *comments);
extern void adw_about_window_set_website(gpointer self, const char *website);
extern void adw_about_window_set_issue_url(gpointer self, const char *url);
extern void adw_about_window_set_copyright(gpointer self, const char *copyright);
extern void adw_about_window_set_license_type(gpointer self, int license_type);
extern void adw_about_window_set_license(gpointer self, const char *license);
extern gpointer adw_style_manager_get_default(void);
extern void adw_style_manager_set_color_scheme(gpointer self, int scheme);

/* GMenu / menu button / actions */
extern gpointer g_menu_new(void);
extern void g_menu_append(gpointer menu, const char *label, const char *action);
extern void g_menu_append_submenu(gpointer menu, const char *label, gpointer submenu);
extern gpointer g_simple_action_new(const char *name, gpointer parameter_type);
extern gpointer g_simple_action_group_new(void);
extern void g_action_map_add_action(gpointer action_map, gpointer action);
extern void gtk_widget_insert_action_group(gpointer w, const char *prefix, gpointer group);
extern gpointer gtk_menu_button_new(void);
extern void gtk_menu_button_set_icon_name(gpointer mb, const char *icon);
extern void gtk_menu_button_set_menu_model(gpointer mb, gpointer menu_model);
extern void gtk_menu_button_set_primary(gpointer mb, gboolean primary);
extern void gtk_menu_button_set_has_frame(gpointer mb, gboolean has_frame);

enum { EV_CLICKED = 1u, EV_TEXT_CHANGED = 3u, EV_VALUE_CHANGED = 4u,
       EV_CLOSE_REQUEST = 7u, EV_SIGNAL = 17u, EV_ACTIVATED = 18u,
       EV_APP_ACTIVATE = 23u };
enum { GDK_CONTROL_MASK = 1 << 2, GDK_SUPER_MASK = 1 << 6,
       GDK_HYPER_MASK = 1 << 7, GDK_META_MASK = 1 << 8 };
#define DANGEROUS_MASK (GDK_CONTROL_MASK | GDK_SUPER_MASK | GDK_HYPER_MASK | GDK_META_MASK)
#define KEY_ESCAPE 0xff1bu
#define KEY_UP 0xff52u
#define KEY_DOWN 0xff54u
#define KEY_W 0x77u

static const char *BUS_NAME = "io.github.hakergeniusz.Emoxidize.Extension";
static const char *OBJECT_PATH = "/io/github/hakergeniusz/Emoxidize";
static gpointer g_bridge_proxy = NULL;
static uint32_t g_bridge_slot = 0u;
static guint g_bridge_watch = 0u;

static void push_event(uint32_t kind, uint32_t slot, int64_t a, int64_t b,
                       const char *text_ptr, size_t len) {
    blood_gobj_push_event(kind, slot, a, b, text_ptr, len);
}

static void push_str(uint32_t kind, uint32_t slot, int64_t a, int64_t b, const char *s) {
    blood_gobj_push_event_cstr(kind, slot, a, b, s ? s : "");
}

static void encode_utf8(uint32_t cp, char out[5]) {
    if (cp < 0x80u) {
        out[0] = (char)cp; out[1] = '\0';
    } else if (cp < 0x800u) {
        out[0] = (char)(0xC0u | (cp >> 6));
        out[1] = (char)(0x80u | (cp & 0x3Fu));
        out[2] = '\0';
    } else if (cp < 0x10000u) {
        out[0] = (char)(0xE0u | (cp >> 12));
        out[1] = (char)(0x80u | ((cp >> 6) & 0x3Fu));
        out[2] = (char)(0x80u | (cp & 0x3Fu));
        out[3] = '\0';
    } else {
        out[0] = (char)(0xF0u | (cp >> 18));
        out[1] = (char)(0x80u | ((cp >> 12) & 0x3Fu));
        out[2] = (char)(0x80u | ((cp >> 6) & 0x3Fu));
        out[3] = (char)(0x80u | (cp & 0x3Fu));
        out[4] = '\0';
    }
}

static gboolean printable_char(uint32_t keyval, uint32_t state, char out[5]) {
    if (state & DANGEROUS_MASK) return 0;
    uint32_t cp = gdk_keyval_to_unicode(keyval);
    if (cp == 0u || cp < 0x20u || cp == 0x7Fu || cp == ' ') return 0;
    encode_utf8(cp, out);
    return 1;
}

/* ---- GApplication / GTK init ---- */

static void on_app_activate(gpointer app, gpointer user_data) {
    (void)app;
    push_event(EV_APP_ACTIVATE, (uint32_t)(uintptr_t)user_data, 0, 0, NULL, 0);
}

int32_t blood_emo_gtk_init(void) {
    return gtk_init_check(NULL, NULL) ? 1 : 0;
}

uint64_t blood_emo_app_new(const char *app_id, int32_t flags, uint32_t activate_slot) {
    adw_init();
    gpointer app = adw_application_new(app_id, flags);
    if (!app) return 0;
    g_object_ref_sink(app);
    (void)g_signal_connect_data(app, "activate", (GCallback)on_app_activate,
        (gpointer)(uintptr_t)activate_slot, NULL, 0);
    return (uint64_t)(uintptr_t)app;
}

/* 0 = primary ready, 1 = remote activation forwarded, -1 = registration error */
int32_t blood_emo_app_register(uint64_t app_raw, int32_t service) {
    gpointer app = (gpointer)(uintptr_t)app_raw;
    if (!app) return -1;
    GError *err = NULL;
    gboolean ok = g_application_register(app, NULL, &err);
    if (err) g_error_free(err);
    if (!ok) return -1;
    if (g_application_get_is_remote(app)) {
        g_application_activate(app);
        return 1;
    }
    g_application_hold(app);
    if (!service) g_application_activate(app);
    return 0;
}

void blood_emo_app_activate(uint64_t app_raw) {
    if (app_raw) g_application_activate((gpointer)(uintptr_t)app_raw);
}

void blood_emo_app_quit(uint64_t app_raw) {
    if (app_raw) g_application_quit((gpointer)(uintptr_t)app_raw);
}

void blood_emo_unref(uint64_t raw) {
    if (raw) g_object_unref((gpointer)(uintptr_t)raw);
}

/* ---- GSettings ---- */

uint64_t blood_emo_settings_new(const char *schema) {
    return (uint64_t)(uintptr_t)g_settings_new(schema);
}

int32_t blood_emo_settings_bool(uint64_t raw, const char *key) {
    return raw && key ? (g_settings_get_boolean((gpointer)(uintptr_t)raw, key) ? 1 : 0) : 0;
}

int32_t blood_emo_settings_set_bool(uint64_t raw, const char *key, int32_t value) {
    return raw && key ? (g_settings_set_boolean((gpointer)(uintptr_t)raw, key, value != 0) ? 1 : 0) : 0;
}

int32_t blood_emo_settings_int(uint64_t raw, const char *key) {
    return raw && key ? (gint)g_settings_get_int((gpointer)(uintptr_t)raw, key) : 0;
}

int32_t blood_emo_settings_set_int(uint64_t raw, const char *key, int32_t value) {
    return raw && key ? (g_settings_set_int((gpointer)(uintptr_t)raw, key, value) ? 1 : 0) : 0;
}

/* Robust skin-tone read: dconf may hold an enum nick (string) or integer. */
int32_t blood_emo_settings_tone(uint64_t raw) {
    if (!raw) return 0;
    gpointer v = g_settings_get_value((gpointer)(uintptr_t)raw, "skin-tone");
    if (!v) return 0;
    int32_t out = 0;
    const char *type = g_variant_get_type_string(v);
    if (type && type[0] == 's') {
        const char *nick = g_variant_get_string(v, NULL);
        if (nick) {
            if (!strcmp(nick, "light")) out = 1;
            else if (!strcmp(nick, "medium-light")) out = 2;
            else if (!strcmp(nick, "medium")) out = 3;
            else if (!strcmp(nick, "medium-dark")) out = 4;
            else if (!strcmp(nick, "dark")) out = 5;
            else if (!strcmp(nick, "all")) out = 6;
        }
    } else {
        int32_t n = g_variant_get_int32(v);
        out = n < 0 ? 0 : (n > 6 ? 6 : n);
    }
    g_variant_unref(v);
    return out;
}

int32_t blood_emo_settings_set_tone(uint64_t raw, int32_t value) {
    if (!raw) return 0;
    int32_t v = value < 0 ? 0 : (value > 6 ? 6 : value);
    return g_settings_set_enum((gpointer)(uintptr_t)raw, "skin-tone", v) ? 1 : 0;
}

/* Newline-joined UTF-8 strv; returns byte count or -1 on error/overflow. */
int64_t blood_emo_settings_strv(uint64_t raw, const char *key, uint8_t *out, size_t cap) {
    if (!raw || !key || !out) return -1;
    char **v = g_settings_get_strv((gpointer)(uintptr_t)raw, key);
    if (!v) return -1;
    size_t used = 0;
    for (size_t i = 0; v[i]; ++i) {
        size_t n = strlen(v[i]);
        if (i > 0) {
            if (used + 1 > cap) { g_strfreev(v); return -1; }
            out[used++] = '\n';
        }
        if (used + n > cap) { g_strfreev(v); return -1; }
        memcpy(out + used, v[i], n);
        used += n;
    }
    g_strfreev(v);
    return (int64_t)used;
}

int32_t blood_emo_settings_set_strv(uint64_t raw, const char *key,
                                    const uint8_t *data, size_t len) {
    if (!raw || !key) return 0;
    gpointer val = NULL;
    if (len == 0) {
        const char *empty[1] = { NULL };
        val = g_variant_new_strv(empty, 0);
    } else {
        char *buf = (char *)malloc(len + 1);
        if (!buf) return 0;
        memcpy(buf, data, len);
        buf[len] = '\0';
        char **parts = g_strsplit(buf, "\n", -1);
        free(buf);
        size_t count = 0;
        if (parts) {
            while (parts[count]) count++;
        }
        val = g_variant_new_strv((const char * const *)parts, (gsize)count);
        if (parts) g_strfreev(parts);
    }
    if (!val) return 0;
    gboolean ok = g_settings_set_value((gpointer)(uintptr_t)raw, key, val);
    return ok ? 1 : 0;
}

static void on_settings_changed(gpointer settings, const char *key, gpointer user_data) {
    (void)settings;
    push_str(EV_SIGNAL, (uint32_t)(uintptr_t)user_data, 0, 0, key);
}

uint64_t blood_emo_settings_connect(uint64_t raw, const char *key, uint32_t slot) {
    if (!raw || !key) return 0;
    char sig[160];
    int n = snprintf(sig, sizeof(sig), "changed::%s", key);
    if (n < 0 || (size_t)n >= sizeof(sig)) return 0;
    return (uint64_t)g_signal_connect_data((gpointer)(uintptr_t)raw, sig,
        (GCallback)on_settings_changed, (gpointer)(uintptr_t)slot, NULL, 0);
}

/* ---- D-Bus paste bridge ---- */

static void on_proxy_ready(gpointer conn, gpointer result, gpointer user_data) {
    (void)user_data;
    GError *err = NULL;
    gpointer p = g_dbus_proxy_new_finish(conn, result, &err);
    if (err) {
        g_error_free(err);
        if (g_bridge_proxy) { g_object_unref(g_bridge_proxy); g_bridge_proxy = NULL; }
        push_str(EV_SIGNAL, g_bridge_slot, 0, 0, "");
        return;
    }
    if (g_bridge_proxy) g_object_unref(g_bridge_proxy);
    g_bridge_proxy = p;
}

static void on_bridge_appeared(gpointer conn, const char *name, const char *owner, gpointer user_data) {
    (void)name; (void)owner; (void)user_data;
    if (g_bridge_proxy) g_object_unref(g_bridge_proxy);
    g_bridge_proxy = NULL;
    push_str(EV_SIGNAL, g_bridge_slot, 1, 0, "");
    /* G_DBUS_PROXY_FLAGS_DO_NOT_AUTO_START = 2 */
    g_dbus_proxy_new(conn, 2u, NULL, BUS_NAME, OBJECT_PATH, BUS_NAME,
        NULL, on_proxy_ready, NULL);
}

static void on_bridge_vanished(gpointer conn, const char *name, gpointer user_data) {
    (void)conn; (void)name; (void)user_data;
    if (g_bridge_proxy) { g_object_unref(g_bridge_proxy); g_bridge_proxy = NULL; }
    push_str(EV_SIGNAL, g_bridge_slot, 0, 0, "");
}

void blood_emo_bridge_init(uint32_t slot) {
    if (g_bridge_watch) return;
    g_bridge_slot = slot;
    g_bridge_watch = g_bus_watch_name(2 /* G_BUS_TYPE_SESSION */, BUS_NAME, 0u,
        (GCallback)on_bridge_appeared, (GCallback)on_bridge_vanished, NULL, NULL);
}

int32_t blood_emo_bridge_paste(const char *text) {
    if (!g_bridge_proxy || !text) return 0;
    GError *err = NULL;
    gpointer params = g_variant_new("(s)", text);
    gpointer res = g_dbus_proxy_call_sync(g_bridge_proxy, "Paste", params,
        0 /* G_DBUS_CALL_FLAGS_NONE */, 3000, NULL, &err);
    if (err) { g_error_free(err); }
    if (res) { g_variant_unref(res); return 1; }
    return 0;
}

/* ---- Gdk clipboard ---- */

int32_t blood_emo_clipboard_set(const char *text) {
    gpointer d = gdk_display_get_default();
    if (!d || !text) return 0;
    gpointer cb = gdk_display_get_clipboard(d);
    if (!cb) return 0;
    gdk_clipboard_set_text(cb, text);
    return 1;
}

static void on_clipboard_store(gpointer clipboard, gpointer result, gpointer user_data) {
    uint32_t slot = (uint32_t)(uintptr_t)user_data;
    GError *err = NULL;
    gboolean ok = gdk_clipboard_store_finish(clipboard, result, &err);
    if (err) g_error_free(err);
    push_event(EV_SIGNAL, slot, ok ? 1 : 0, 0, NULL, 0);
}

int32_t blood_emo_clipboard_store(uint32_t slot) {
    gpointer d = gdk_display_get_default();
    if (!d) return 0;
    gpointer cb = gdk_display_get_clipboard(d);
    if (!cb) return 0;
    gdk_clipboard_store_async(cb, 0, NULL, on_clipboard_store, (gpointer)(uintptr_t)slot);
    return 1;
}

typedef struct { gboolean done; char *text; } ClipRead;
static void on_clip_read(gpointer clipboard, gpointer result, gpointer user_data) {
    ClipRead *c = (ClipRead *)user_data;
    GError *err = NULL;
    c->text = gdk_clipboard_read_text_finish(clipboard, result, &err);
    if (err) g_error_free(err);
    c->done = 1;
}

int64_t blood_emo_clipboard_get(uint8_t *out, size_t cap) {
    gpointer d = gdk_display_get_default();
    if (!d || !out) return -1;
    gpointer cb = gdk_display_get_clipboard(d);
    if (!cb) return -1;
    ClipRead c = { 0, NULL };
    gdk_clipboard_read_text_async(cb, NULL, (GAsyncReadyCallback)on_clip_read, &c);
    for (int i = 0; i < 200 && !c.done; ++i) {
        g_main_context_iteration(NULL, 1);
    }
    if (!c.text) return -1;
    size_t n = strlen(c.text);
    if (n > cap) { g_free(c.text); return -1; }
    memcpy(out, c.text, n);
    g_free(c.text);
    return (int64_t)n;
}

/* ---- Event controller helpers ---- */

static gboolean on_window_key(gpointer controller, guint32 keyval, guint32 keycode,
                              guint32 state, gpointer user_data) {
    (void)controller; (void)keycode;
    uint32_t slot = (uint32_t)(uintptr_t)user_data;
    char ch[5] = { 0 };
    gboolean has_ch = printable_char(keyval, state, ch);
    push_event(EV_SIGNAL, slot, (int64_t)keyval, (int64_t)state,
               has_ch ? ch : "", has_ch ? strlen(ch) : 0);
    if (keyval == KEY_ESCAPE || has_ch) return 1;
    return 0;
}

static gboolean on_entry_key(gpointer controller, guint32 keyval, guint32 keycode,
                             guint32 state, gpointer user_data) {
    (void)controller; (void)keycode;
    uint32_t slot = (uint32_t)(uintptr_t)user_data;
    push_event(EV_SIGNAL, slot, (int64_t)keyval, (int64_t)state, NULL, 0);
    if (keyval == KEY_UP || keyval == KEY_DOWN) return 1;
    return 0;
}

static gboolean on_prefs_key(gpointer controller, guint32 keyval, guint32 keycode,
                             guint32 state, gpointer user_data) {
    (void)controller; (void)keycode;
    uint32_t slot = (uint32_t)(uintptr_t)user_data;
    push_event(EV_SIGNAL, slot, (int64_t)keyval, (int64_t)state, NULL, 0);
    gboolean ctrl = (state & GDK_CONTROL_MASK) != 0;
    if (keyval == KEY_ESCAPE || (ctrl && keyval == KEY_W)) return 1;
    return 0;
}

static void connect_key_controller(gpointer widget, gint phase, uint32_t slot,
                                   gpointer callback) {
    gpointer c = gtk_event_controller_key_new();
    if (!c) return;
    gtk_event_controller_set_propagation_phase(c, phase);
    (void)g_signal_connect_data(c, "key-pressed", (GCallback)callback,
        (gpointer)(uintptr_t)slot, NULL, 0);
    gtk_widget_add_controller(widget, c);
}

void blood_emo_window_connect_key(uint64_t win, uint32_t slot) {
    if (win) connect_key_controller((gpointer)(uintptr_t)win, 1 /* CAPTURE */, slot,
        (gpointer)on_window_key);
}

void blood_emo_prefs_connect_key(uint64_t win, uint32_t slot) {
    if (win) connect_key_controller((gpointer)(uintptr_t)win, 1 /* CAPTURE */, slot,
        (gpointer)on_prefs_key);
}

/* ---- Generic widget setters ---- */

void blood_emo_widget_set_visible(uint64_t w, int32_t vis) {
    if (w) gtk_widget_set_visible((gpointer)(uintptr_t)w, vis != 0);
}

int32_t blood_emo_widget_get_visible(uint64_t w) {
    return w ? (gtk_widget_get_visible((gpointer)(uintptr_t)w) ? 1 : 0) : 0;
}

void blood_emo_widget_set_sensitive(uint64_t w, int32_t sens) {
    if (w) gtk_widget_set_sensitive((gpointer)(uintptr_t)w, sens != 0);
}

void blood_emo_widget_add_css_class(uint64_t w, const char *cls) {
    if (w && cls) gtk_widget_add_css_class((gpointer)(uintptr_t)w, cls);
}

void blood_emo_widget_remove_css_class(uint64_t w, const char *cls) {
    if (w && cls) gtk_widget_remove_css_class((gpointer)(uintptr_t)w, cls);
}

void blood_emo_widget_set_css_classes(uint64_t w, const char *classes) {
    if (!w) return;
    gpointer p = (gpointer)(uintptr_t)w;
    if (classes && *classes) {
        char *copy = strdup(classes);
        if (copy) {
            char *cur = copy;
            while (*cur) {
                char *sp = strchr(cur, ' ');
                if (sp) *sp = '\0';
                if (*cur) gtk_widget_remove_css_class(p, cur);
                cur = sp ? sp + 1 : cur + strlen(cur);
            }
            free(copy);
            copy = strdup(classes);
        }
        if (copy) {
            char *cur = copy;
            while (*cur) {
                char *sp = strchr(cur, ' ');
                if (sp) *sp = '\0';
                if (*cur) gtk_widget_add_css_class(p, cur);
                cur = sp ? sp + 1 : cur + strlen(cur);
            }
            free(copy);
        }
    }
}

void blood_emo_widget_set_margins(uint64_t w, int32_t top, int32_t bottom,
                                  int32_t start, int32_t end) {
    if (!w) return;
    gpointer p = (gpointer)(uintptr_t)w;
    gtk_widget_set_margin_top(p, top);
    gtk_widget_set_margin_bottom(p, bottom);
    gtk_widget_set_margin_start(p, start);
    gtk_widget_set_margin_end(p, end);
}

void blood_emo_widget_set_align(uint64_t w, int32_t halign, int32_t valign) {
    if (!w) return;
    gpointer p = (gpointer)(uintptr_t)w;
    gtk_widget_set_halign(p, halign);
    gtk_widget_set_valign(p, valign);
}

void blood_emo_widget_set_expand(uint64_t w, int32_t hexpand, int32_t vexpand) {
    if (!w) return;
    gpointer p = (gpointer)(uintptr_t)w;
    gtk_widget_set_hexpand(p, hexpand != 0);
    gtk_widget_set_vexpand(p, vexpand != 0);
}

void blood_emo_widget_set_size_request(uint64_t w, int32_t width, int32_t height) {
    if (w) gtk_widget_set_size_request((gpointer)(uintptr_t)w, width, height);
}

void blood_emo_widget_set_tooltip(uint64_t w, const char *text) {
    if (w && text) gtk_widget_set_tooltip_text((gpointer)(uintptr_t)w, text);
}

void blood_emo_widget_set_focusable(uint64_t w, int32_t focusable) {
    if (w) gtk_widget_set_focusable((gpointer)(uintptr_t)w, focusable != 0);
}

int32_t blood_emo_widget_grab_focus(uint64_t w) {
    return w ? (gtk_widget_grab_focus((gpointer)(uintptr_t)w) ? 1 : 0) : 0;
}

int32_t blood_emo_widget_has_focus(uint64_t w) {
    return w ? (gtk_widget_has_focus((gpointer)(uintptr_t)w) ? 1 : 0) : 0;
}

void blood_emo_label_set_text(uint64_t lbl, const char *text) {
    if (lbl && text) gtk_label_set_text((gpointer)(uintptr_t)lbl, text);
}

void blood_emo_label_set_xalign(uint64_t lbl, float xalign) {
    if (lbl) gtk_label_set_xalign((gpointer)(uintptr_t)lbl, xalign);
}

void blood_emo_label_set_max_width_chars(uint64_t lbl, int32_t n) {
    if (lbl) gtk_label_set_max_width_chars((gpointer)(uintptr_t)lbl, n);
}

void blood_emo_label_set_ellipsize(uint64_t lbl, int32_t mode) {
    if (lbl) gtk_label_set_ellipsize((gpointer)(uintptr_t)lbl, mode);
}

/* ---- Picker window ---- */

uint64_t blood_emo_window_new(uint64_t app, const char *title, int32_t w, int32_t h,
                              uint32_t close_slot) {
    gpointer win = adw_application_window_new((gpointer)(uintptr_t)app);
    if (!win) return 0;
    g_object_ref_sink(win);
    gtk_window_set_title(win, title ? title : "Emoxidize");
    gtk_window_set_default_size(win, w, h);
    (void)g_signal_connect_data(win, "close-request", (GCallback)on_close_request,
        (gpointer)(uintptr_t)close_slot, NULL, 0);
    return (uint64_t)(uintptr_t)win;
}

static gboolean on_close_request(gpointer win, gpointer user_data) {
    (void)win;
    push_event(EV_CLOSE_REQUEST, (uint32_t)(uintptr_t)user_data, 0, 0, NULL, 0);
    return 1; /* stop other handlers */
}

void blood_emo_window_set_title(uint64_t win, const char *title) {
    if (win && title) gtk_window_set_title((gpointer)(uintptr_t)win, title);
}

void blood_emo_window_set_default_size(uint64_t win, int32_t w, int32_t h) {
    if (win) gtk_window_set_default_size((gpointer)(uintptr_t)win, w, h);
}

void blood_emo_window_present(uint64_t win) {
    if (win) gtk_window_present((gpointer)(uintptr_t)win);
}

void blood_emo_window_close(uint64_t win) {
    if (win) gtk_window_close((gpointer)(uintptr_t)win);
}

void blood_emo_window_set_child(uint64_t win, uint64_t child) {
    if (!win || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    adw_application_window_set_content((gpointer)(uintptr_t)win, (gpointer)(uintptr_t)child);
}

void blood_emo_prefs_set_child(uint64_t win, uint64_t child) {
    if (!win || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    adw_window_set_content((gpointer)(uintptr_t)win, (gpointer)(uintptr_t)child);
}

void blood_emo_window_set_titlebar(uint64_t win, uint64_t bar) {
    if (!win || !bar) return;
    g_object_ref((gpointer)(uintptr_t)bar);
    gtk_window_set_titlebar((gpointer)(uintptr_t)win, (gpointer)(uintptr_t)bar);
}

uint64_t blood_emo_header_bar_new(void) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(gtk_header_bar_new());
}

void blood_emo_header_bar_pack_start(uint64_t bar, uint64_t child) {
    if (!bar || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_header_bar_pack_start((gpointer)(uintptr_t)bar, (gpointer)(uintptr_t)child);
}

void blood_emo_header_bar_pack_end(uint64_t bar, uint64_t child) {
    if (!bar || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_header_bar_pack_end((gpointer)(uintptr_t)bar, (gpointer)(uintptr_t)child);
}

void blood_emo_header_bar_set_show_title_buttons(uint64_t bar, int32_t show) {
    if (bar) gtk_header_bar_set_show_title_buttons((gpointer)(uintptr_t)bar, show != 0);
}

void blood_emo_header_bar_set_title_widget(uint64_t bar, uint64_t child) {
    if (!bar || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_header_bar_set_title_widget((gpointer)(uintptr_t)bar, (gpointer)(uintptr_t)child);
}

uint64_t blood_emo_box_new(int32_t vertical, int32_t spacing) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(gtk_box_new(vertical ? 1 : 0, spacing));
}

void blood_emo_box_append(uint64_t box, uint64_t child) {
    if (!box || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_box_append((gpointer)(uintptr_t)box, (gpointer)(uintptr_t)child);
}

void blood_emo_box_set_homogeneous(uint64_t box, int32_t homo) {
    if (box) gtk_box_set_homogeneous((gpointer)(uintptr_t)box, homo != 0);
}

uint64_t blood_emo_label_new(const char *text) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(gtk_label_new(text ? text : ""));
}

static void on_button_clicked(gpointer btn, gpointer user_data) {
    (void)btn;
    uint64_t packed = (uint64_t)(uintptr_t)user_data;
    uint32_t slot = (uint32_t)(packed >> 32);
    int32_t data = (int32_t)(packed & 0xFFFFFFFFu);
    push_event(EV_CLICKED, slot, (int64_t)data, 0, NULL, 0);
}

uint64_t blood_emo_button_new(const char *label, const char *icon,
                              uint32_t slot, int32_t data) {
    gpointer btn = (icon && *icon) ? gtk_button_new_from_icon_name(icon)
                        : gtk_button_new_with_label(label ? label : "");
    if (!btn) return 0;
    g_object_ref_sink(btn);
    uint64_t packed = ((uint64_t)slot << 32) | (uint32_t)data;
    (void)g_signal_connect_data(btn, "clicked", (GCallback)on_button_clicked,
        (gpointer)(uintptr_t)packed, NULL, 0);
    return (uint64_t)(uintptr_t)btn;
}

void blood_emo_button_set_child(uint64_t btn, uint64_t child) {
    if (!btn || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_button_set_child((gpointer)(uintptr_t)btn, (gpointer)(uintptr_t)child);
}

uint64_t blood_emo_separator_new(void) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(gtk_separator_new(1));
}

uint64_t blood_emo_scrolled_new(void) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(gtk_scrolled_window_new());
}

void blood_emo_scrolled_set_child(uint64_t sw, uint64_t child) {
    if (!sw || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_scrolled_window_set_child((gpointer)(uintptr_t)sw, (gpointer)(uintptr_t)child);
}

void blood_emo_scrolled_set_policy(uint64_t sw, int32_t hp, int32_t vp) {
    if (sw) gtk_scrolled_window_set_policy((gpointer)(uintptr_t)sw, hp, vp);
}

/* ---- Search entry ---- */

static void on_search_changed(gpointer ed, gpointer user_data) {
    push_str(EV_TEXT_CHANGED, (uint32_t)(uintptr_t)user_data, 0, 0,
             gtk_editable_get_text(ed));
}

static void on_entry_activate(gpointer ed, gpointer user_data) {
    (void)ed;
    push_event(EV_ACTIVATED, (uint32_t)(uintptr_t)user_data, 0, 0, NULL, 0);
}

uint64_t blood_emo_search_entry_new(const char *placeholder, uint32_t changed_slot,
                                    uint32_t activate_slot, uint32_t key_slot) {
    gpointer ed = gtk_search_entry_new();
    if (!ed) return 0;
    g_object_ref_sink(ed);
    if (placeholder) gtk_search_entry_set_placeholder_text(ed, placeholder);
    gtk_widget_set_size_request(ed, -1, -1);
    g_object_set(ed, "width-chars", 15, "hexpand", 1, "valign", 2, NULL);
    (void)g_signal_connect_data(ed, "search-changed", (GCallback)on_search_changed,
        (gpointer)(uintptr_t)changed_slot, NULL, 0);
    (void)g_signal_connect_data(ed, "activate", (GCallback)on_entry_activate,
        (gpointer)(uintptr_t)activate_slot, NULL, 0);
    connect_key_controller(ed, 2 /* BUBBLE */, key_slot, (gpointer)on_entry_key);
    return (uint64_t)(uintptr_t)ed;
}

void blood_emo_search_entry_set_text(uint64_t ed, const char *text) {
    if (!ed || !text) return;
    gpointer p = (gpointer)(uintptr_t)ed;
    const char *cur = gtk_editable_get_text(p);
    if (!cur || strcmp(cur, text) != 0) gtk_editable_set_text(p, text);
}

void blood_emo_entry_insert_char(uint64_t ed, const char *utf8_char) {
    if (!ed || !utf8_char || !*utf8_char) return;
    gpointer p = (gpointer)(uintptr_t)ed;
    gint start = 0, end = 0;
    if (gtk_editable_get_selection_bounds(p, &start, &end) && start != end) {
        gtk_editable_delete_selection(p);
    } else {
        start = gtk_editable_get_position(p);
    }
    gint pos = start;
    gtk_editable_insert_text(p, utf8_char, -1, &pos);
    gtk_editable_set_position(p, pos);
}

uint64_t blood_emo_entry_new(const char *text, int32_t editable) {
    gpointer ed = gtk_entry_new();
    if (!ed) return 0;
    g_object_ref_sink(ed);
    if (text) gtk_editable_set_text(ed, text);
    g_object_set(ed, "editable", editable ? 1 : 0, NULL);
    return (uint64_t)(uintptr_t)ed;
}

void blood_emo_entry_set_width_chars(uint64_t ed, int32_t n) {
    if (ed) g_object_set((gpointer)(uintptr_t)ed, "width-chars", n, NULL);
}

/* ---- FlowBox emoji grid ---- */

uint64_t blood_emo_flow_new(void) {
    gpointer flow = gtk_flow_box_new();
    if (!flow) return 0;
    g_object_ref_sink(flow);
    gtk_flow_box_set_selection_mode(flow, 0 /* GTK_SELECTION_NONE */);
    gtk_flow_box_set_activate_on_single_click(flow, 1);
    gtk_flow_box_set_column_spacing(flow, 6);
    gtk_flow_box_set_row_spacing(flow, 6);
    gtk_widget_set_margin_top(flow, 8);
    gtk_widget_set_margin_bottom(flow, 8);
    gtk_widget_set_margin_start(flow, 8);
    gtk_widget_set_margin_end(flow, 8);
    gtk_widget_set_halign(flow, 3 /* CENTER */);
    gtk_widget_set_valign(flow, 1 /* START */);
    return (uint64_t)(uintptr_t)flow;
}

void blood_emo_flow_set_columns(uint64_t flow, int32_t columns) {
    if (!flow || columns <= 0) return;
    gtk_flow_box_set_min_children_per_line((gpointer)(uintptr_t)flow, (guint)columns);
    gtk_flow_box_set_max_children_per_line((gpointer)(uintptr_t)flow, (guint)columns);
}

void blood_emo_flow_append(uint64_t flow, uint64_t child) {
    if (!flow || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    gtk_flow_box_append((gpointer)(uintptr_t)flow, (gpointer)(uintptr_t)child);
}

void blood_emo_flow_remove(uint64_t flow, uint64_t child) {
    if (!flow || !child) return;
    gtk_flow_box_remove((gpointer)(uintptr_t)flow, (gpointer)(uintptr_t)child);
}

int64_t blood_emo_flow_focused_index(uint64_t flow) {
    if (!flow) return -1;
    gpointer child = gtk_widget_get_first_child((gpointer)(uintptr_t)flow);
    int64_t idx = 0;
    while (child) {
        gpointer btn = gtk_flow_box_child_get_child(child);
        if (btn && gtk_widget_has_focus(btn)) return idx;
        child = gtk_widget_get_next_sibling(child);
        idx++;
    }
    return -1;
}

int32_t blood_emo_flow_focus_index(uint64_t flow, int64_t index) {
    if (!flow || index < 0) return 0;
    gpointer child = gtk_widget_get_first_child((gpointer)(uintptr_t)flow);
    int64_t idx = 0;
    while (child) {
        if (idx == index) {
            gpointer btn = gtk_flow_box_child_get_child(child);
            return btn && gtk_widget_grab_focus(btn) ? 1 : 0;
        }
        child = gtk_widget_get_next_sibling(child);
        idx++;
    }
    return 0;
}

/* ---- Preferences widgets ---- */

uint64_t blood_emo_adw_window_new(uint64_t parent, int32_t w, int32_t h, uint32_t key_slot) {
    gpointer win = adw_window_new();
    if (!win) return 0;
    g_object_ref_sink(win);
    if (parent) {
        gtk_window_set_transient_for(win, (gpointer)(uintptr_t)parent);
        gtk_window_set_modal(win, 1);
    }
    gtk_window_set_default_size(win, w, h);
    gtk_window_set_hide_on_close(win, 1);
    connect_key_controller(win, 1 /* CAPTURE */, key_slot, (gpointer)on_prefs_key);
    return (uint64_t)(uintptr_t)win;
}

uint64_t blood_emo_prefs_group_new(void) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(adw_preferences_group_new());
}

void blood_emo_prefs_group_add(uint64_t group, uint64_t row) {
    if (!group || !row) return;
    g_object_ref((gpointer)(uintptr_t)row);
    adw_preferences_group_add((gpointer)(uintptr_t)group, (gpointer)(uintptr_t)row);
}

uint64_t blood_emo_action_row_new(const char *title, const char *subtitle) {
    gpointer row = adw_action_row_new();
    if (!row) return 0;
    g_object_ref_sink(row);
    adw_preferences_row_set_title((gpointer)(uintptr_t)row, title ? title : "");
    if (subtitle) adw_action_row_set_subtitle((gpointer)(uintptr_t)row, subtitle);
    return (uint64_t)(uintptr_t)row;
}

void blood_emo_action_row_add_suffix(uint64_t row, uint64_t child) {
    if (!row || !child) return;
    g_object_ref((gpointer)(uintptr_t)child);
    adw_action_row_add_suffix((gpointer)(uintptr_t)row, (gpointer)(uintptr_t)child);
}

static void on_switch_active(gpointer row, gpointer pspec, gpointer user_data) {
    (void)pspec;
    uint64_t packed = (uint64_t)(uintptr_t)user_data;
    uint32_t slot = (uint32_t)(packed >> 32);
    int32_t id = (int32_t)(packed & 0xFFFFFFFFu);
    int32_t active = adw_switch_row_get_active(row) ? 1 : 0;
    push_event(EV_VALUE_CHANGED, slot, (int64_t)id, (int64_t)active, NULL, 0);
}

uint64_t blood_emo_switch_row_new(const char *title, const char *subtitle,
                                  int32_t active, int32_t sensitive,
                                  uint32_t slot, int32_t id) {
    gpointer row = adw_switch_row_new();
    if (!row) return 0;
    g_object_ref_sink(row);
    adw_preferences_row_set_title((gpointer)(uintptr_t)row, title ? title : "");
    if (subtitle) adw_action_row_set_subtitle((gpointer)(uintptr_t)row, subtitle);
    adw_switch_row_set_active((gpointer)(uintptr_t)row, active != 0);
    gtk_widget_set_sensitive(row, sensitive != 0);
    uint64_t packed = ((uint64_t)slot << 32) | (uint32_t)id;
    (void)g_signal_connect_data(row, "notify::active", (GCallback)on_switch_active,
        (gpointer)(uintptr_t)packed, NULL, 0);
    return (uint64_t)(uintptr_t)row;
}

int32_t blood_emo_switch_row_get_active(uint64_t row) {
    return row && adw_switch_row_get_active((gpointer)(uintptr_t)row) ? 1 : 0;
}

void blood_emo_switch_row_set_active(uint64_t row, int32_t active) {
    if (row) adw_switch_row_set_active((gpointer)(uintptr_t)row, active != 0);
}

static void on_spin_value(gpointer spin, gpointer user_data) {
    uint64_t packed = (uint64_t)(uintptr_t)user_data;
    uint32_t slot = (uint32_t)(packed >> 32);
    int32_t id = (int32_t)(packed & 0xFFFFFFFFu);
    double v = gtk_spin_button_get_value(spin);
    int64_t bits = 0;
    memcpy(&bits, &v, sizeof(double));
    push_event(EV_VALUE_CHANGED, slot, (int64_t)id, bits, NULL, 0);
}

uint64_t blood_emo_spin_new(double min, double max, double step, double value,
                            uint32_t slot, int32_t id) {
    gpointer spin = gtk_spin_button_new_with_range(min, max, step);
    if (!spin) return 0;
    g_object_ref_sink(spin);
    gtk_spin_button_set_value(spin, value);
    uint64_t packed = ((uint64_t)slot << 32) | (uint32_t)id;
    (void)g_signal_connect_data(spin, "value-changed", (GCallback)on_spin_value,
        (gpointer)(uintptr_t)packed, NULL, 0);
    return (uint64_t)(uintptr_t)spin;
}

double blood_emo_spin_get_value(uint64_t spin) {
    return spin ? gtk_spin_button_get_value((gpointer)(uintptr_t)spin) : 0.0;
}

void blood_emo_spin_set_value(uint64_t spin, double value) {
    if (spin) gtk_spin_button_set_value((gpointer)(uintptr_t)spin, value);
}

uint64_t blood_emo_dropdown_new(const uint8_t *items_ptr, size_t items_len,
                                uint32_t selected, uint32_t slot) {
    if (!items_ptr || items_len == 0) return 0;
    char *joined = (char *)malloc(items_len + 1);
    if (!joined) return 0;
    memcpy(joined, items_ptr, items_len);
    joined[items_len] = '\0';
    char **items = g_strsplit(joined, "\n", -1);
    free(joined);
    if (!items) return 0;
    gpointer list = gtk_string_list_new((const char * const *)items);
    g_strfreev(items);
    if (!list) return 0;
    unsigned long string_obj = g_type_from_name("GtkStringObject");
    gpointer expr = string_obj ? gtk_property_expression_new(string_obj, NULL, "string") : NULL;
    gpointer dd = gtk_drop_down_new(list, expr);
    g_object_unref(list);
    if (!dd) return 0;
    g_object_ref_sink(dd);
    gtk_drop_down_set_selected(dd, selected);
    (void)g_signal_connect_data(dd, "notify::selected", (GCallback)on_dropdown_changed,
        (gpointer)(uintptr_t)slot, NULL, 0);
    return (uint64_t)(uintptr_t)dd;
}

static void on_dropdown_changed(gpointer dd, gpointer pspec, gpointer user_data) {
    (void)pspec;
    push_event(EV_VALUE_CHANGED, (uint32_t)(uintptr_t)user_data,
               (int64_t)gtk_drop_down_get_selected(dd), 0, NULL, 0);
}

uint32_t blood_emo_dropdown_get_selected(uint64_t dd) {
    return dd ? (uint32_t)gtk_drop_down_get_selected((gpointer)(uintptr_t)dd) : 0u;
}

void blood_emo_dropdown_set_selected(uint64_t dd, uint32_t pos) {
    if (dd) gtk_drop_down_set_selected((gpointer)(uintptr_t)dd, pos);
}

uint64_t blood_emo_link_button_new(const char *uri, const char *label) {
    return (uint64_t)(uintptr_t)g_object_ref_sink(
        gtk_link_button_new_with_label(uri ? uri : "", label ? label : ""));
}

int32_t blood_emo_css_apply(const char *css) {
    if (!css) return 0;
    gpointer display = gdk_display_get_default();
    if (!display) return 0;
    gpointer provider = gtk_css_provider_new();
    if (!provider) return 0;
    gtk_css_provider_load_from_string(provider, css);
    gtk_style_context_add_provider_for_display(display, provider, 600u);
    g_object_unref(provider);
    return 1;
}


/* ---- Header hamburger menu, theme and About page ---- */

static void on_menu_action(gpointer action, gpointer parameter, gpointer user_data) {
    (void)action;
    (void)parameter;
    uint64_t packed = (uint64_t)(uintptr_t)user_data;
    uint32_t slot = (uint32_t)(packed >> 32);
    int32_t id = (int32_t)(packed & 0xFFFFFFFFu);
    push_event(EV_CLICKED, slot, (int64_t)id, 0, NULL, 0);
}

static void add_menu_action(gpointer group, const char *name, uint32_t slot, int32_t id) {
    gpointer action = g_simple_action_new(name, NULL);
    if (!action) return;
    uint64_t packed = ((uint64_t)slot << 32) | (uint32_t)id;
    (void)g_signal_connect_data(action, "activate", (GCallback)on_menu_action,
        (gpointer)(uintptr_t)packed, NULL, 0);
    g_action_map_add_action(group, action);
}

uint64_t blood_emo_menu_button_new(uint64_t win, const char *tooltip,
                                   const char *settings_label, const char *theme_label,
                                   const char *system_label, const char *light_label,
                                   const char *dark_label, const char *about_label,
                                   uint32_t slot) {
    if (!win) return 0;
    gpointer group = g_simple_action_group_new();
    if (!group) return 0;
    add_menu_action(group, "settings", slot, 0);
    add_menu_action(group, "theme-system", slot, 1);
    add_menu_action(group, "theme-light", slot, 2);
    add_menu_action(group, "theme-dark", slot, 3);
    add_menu_action(group, "about", slot, 4);
    gtk_widget_insert_action_group((gpointer)(uintptr_t)win, "win", group);

    gpointer theme = g_menu_new();
    if (theme) {
        g_menu_append(theme, system_label ? system_label : "System", "win.theme-system");
        g_menu_append(theme, light_label ? light_label : "Light", "win.theme-light");
        g_menu_append(theme, dark_label ? dark_label : "Dark", "win.theme-dark");
    }
    gpointer menu = g_menu_new();
    if (menu) {
        g_menu_append(menu, settings_label ? settings_label : "Settings", "win.settings");
        if (theme) g_menu_append_submenu(menu, theme_label ? theme_label : "Theme", theme);
        g_menu_append(menu, about_label ? about_label : "About Emoxidize", "win.about");
    }
    gpointer mb = gtk_menu_button_new();
    if (!mb) return 0;
    g_object_ref_sink(mb);
    gtk_menu_button_set_icon_name(mb, "open-menu-symbolic");
    gtk_menu_button_set_primary(mb, 1);
    gtk_menu_button_set_has_frame(mb, 0);
    if (menu) gtk_menu_button_set_menu_model(mb, menu);
    if (tooltip) gtk_widget_set_tooltip_text(mb, tooltip);
    return (uint64_t)(uintptr_t)mb;
}

void blood_emo_set_theme(int32_t theme) {
    gpointer manager = adw_style_manager_get_default();
    if (!manager) return;
    int scheme = 0; /* ADW_COLOR_SCHEME_DEFAULT */
    if (theme == 1) scheme = 1; /* ADW_COLOR_SCHEME_FORCE_LIGHT */
    else if (theme == 2) scheme = 4; /* ADW_COLOR_SCHEME_FORCE_DARK */
    adw_style_manager_set_color_scheme(manager, scheme);
}

static gpointer g_about_window = NULL;

void blood_emo_show_about(uint64_t parent, const char *app_name, const char *icon,
                          const char *version, const char *comments,
                          const char *developer, const char *copyright,
                          const char *website, const char *issue_url,
                          const char *release_notes, const char *license_text) {
    if (!g_about_window) {
        g_about_window = adw_about_window_new();
        if (!g_about_window) return;
        g_object_ref_sink(g_about_window);
        if (parent) gtk_window_set_transient_for(g_about_window, (gpointer)(uintptr_t)parent);
        gtk_window_set_modal(g_about_window, 1);
        gtk_window_set_hide_on_close(g_about_window, 1);
        adw_about_window_set_application_name(g_about_window, app_name ? app_name : "Emoxidize");
        adw_about_window_set_application_icon(g_about_window,
            icon ? icon : "io.github.hakergeniusz.Emoxidize");
        adw_about_window_set_version(g_about_window, version ? version : "1.0.0");
        adw_about_window_set_comments(g_about_window, comments ? comments : "");
        adw_about_window_set_developer_name(g_about_window, developer ? developer : "hakergeniusz");
        adw_about_window_set_copyright(g_about_window, copyright ? copyright : "© 2026-latest hakergeniusz");
        adw_about_window_set_website(g_about_window, website ? website : "");
        adw_about_window_set_issue_url(g_about_window, issue_url ? issue_url : "");
        adw_about_window_set_release_notes_version(g_about_window, version ? version : "1.0.0");
        adw_about_window_set_release_notes(g_about_window, release_notes ? release_notes : "");
        adw_about_window_set_license_type(g_about_window, 1 /* GTK_LICENSE_CUSTOM */);
        adw_about_window_set_license(g_about_window, license_text ? license_text : "MITNC-1.0-Contributor");
    }
    gtk_window_present(g_about_window);
}
