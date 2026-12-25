//! Minimal built-in translations. English is the source language and the
//! fallback for any key missing from the selected language.
//!
//! The key of every entry is the English source string itself, so the
//! fallback path costs nothing. Use `tr()` for static strings and `trf!()`
//! for templates with `{}` placeholders (argument order must match the
//! English source, and every translation must keep the same number and
//! order of `{}` markers).
//!
//! Language selection: `$<APP>_LANG` > `LANGUAGE` > `LC_ALL` > `LC_MESSAGES`
//! > `LANG`. Unrecognized values fall back to English.

const ENV_VAR: &str = "EMOXIDIZE_LANG";

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Lang {
    English,
    Polish,
    German,
    French,
    Spanish,
}

impl Lang {
    fn from_code(code: &str) -> Option<Lang> {
        match code.to_ascii_lowercase().get(..2)? {
            "en" => Some(Lang::English),
            "pl" => Some(Lang::Polish),
            "de" => Some(Lang::German),
            "fr" => Some(Lang::French),
            "es" => Some(Lang::Spanish),
            _ => None,
        }
    }
}

static LANG: std::sync::OnceLock<Lang> = std::sync::OnceLock::new();

/// Force a language (tests only). First call wins; later calls are ignored.
#[doc(hidden)]
#[cfg(test)]
pub fn set_for_tests(lang: Lang) {
    let _ = LANG.set(lang);
}

/// Parse one locale value (e.g. "pl_PL.UTF-8@euro") into a language.
/// "C" and "POSIX" are not languages — they map to no language.
fn from_locale(v: &str) -> Option<Lang> {
    let v = v.trim();
    if v.is_empty() || v == "C" || v == "POSIX" {
        return None;
    }
    Lang::from_code(v.split(['.', '@']).next().unwrap_or("").trim())
}

/// Locale resolution, gettext-style:
/// `$<APP>_LANG` (explicit override) → `LANGUAGE` → `LC_ALL` → `LC_MESSAGES` → `LANG`.
/// A locale of "C"/"POSIX" disables translations entirely (English), matching
/// gettext: LANGUAGE is ignored when the locale is C.
fn detect() -> Lang {
    if let Ok(v) = std::env::var(ENV_VAR) {
        return from_locale(&v).unwrap_or(Lang::English);
    }
    let effective = ["LC_ALL", "LC_MESSAGES", "LANG"]
        .iter()
        .filter_map(|k| std::env::var(k).ok())
        .map(|v| v.trim().to_string())
        .find(|v| !v.is_empty());
    let is_c = effective.as_deref().is_none_or(|e| e == "C" || e == "POSIX");
    if !is_c {
        if let Ok(v) = std::env::var("LANGUAGE") {
            for part in v.split(':') {
                if let Some(lang) = from_locale(part) {
                    return lang;
                }
            }
        }
    }
    effective.and_then(|e| from_locale(&e)).unwrap_or(Lang::English)
}

/// The language the UI uses (detected once on first use).
pub fn current() -> Lang {
    *LANG.get_or_init(detect)
}

/// Translate a static UI string. Unknown keys pass through unchanged.
pub fn tr(key: &'static str) -> &'static str {
    let table: fn(&'static str) -> Option<&'static str> = match current() {
        Lang::English => |_| None,
        Lang::Polish => pl,
        Lang::German => de,
        Lang::French => fr,
        Lang::Spanish => es,
    };
    table(key).unwrap_or(key)
}

/// Substitute `{}` placeholders in a translated template, in order of
/// appearance. Used by [`trf!`].
#[doc(hidden)]
#[inline]
#[allow(dead_code)] // trf! is available for future parameterized strings
pub fn fill(template: &str, args: &[String]) -> String {
    let mut out = String::with_capacity(template.len() + 16);
    let mut rest = template;
    let mut args = args.iter();
    while let Some(i) = rest.find("{}") {
        out.push_str(&rest[..i]);
        match args.next() {
            Some(a) => out.push_str(a),
            None => out.push_str("{}"),
        }
        rest = &rest[i + 2..];
    }
    out.push_str(rest);
    out
}

#[doc(hidden)]
#[inline]
pub fn __to_string<T: std::fmt::Display>(v: &T) -> String {
    v.to_string()
}

/// Translate a template string and substitute `{}` placeholders in order.
#[macro_export]
macro_rules! trf {
    ($key:literal $(, $arg:expr)* $(,)?) => {{
        let t = $crate::i18n::tr($key);
        $crate::i18n::fill(t, &[$($crate::i18n::__to_string(&$arg)),*])
    }};
}


fn pl(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Recents" => "Ostatnie",
        "Smileys" => "Buźki",
        "People" => "Ludzie",
        "Animals" => "Zwierzęta",
        "Food" => "Jedzenie",
        "Travel" => "Podróże",
        "Activities" => "Aktywności",
        "Objects" => "Przedmioty",
        "Symbols" => "Symbole",
        "Flags" => "Flagi",
        "Preferences" => "Preferencje",
        "Search emojis..." => "Szukaj emoji…",
        "Close" => "Zamknij",
        "Extension" => "Rozszerzenie",
        "Paste automatically" => "Wklejaj automatycznie",
        "Paste the selected emoji directly into the focused window (requires the GNOME Shell extension)" => "Wklej wybrane emoji bezpośrednio do aktywnego okna (wymaga rozszerzenia GNOME Shell)",
        "GNOME Shell Extension" => "Rozszerzenie GNOME Shell",
        "Ships with the emoxidize packages; install the extension (see the project README) and run: gnome-extensions enable emoxidize@hakergeniusz" => "Dostarczane z pakietami emoxidize; zainstaluj rozszerzenie (zobacz README projektu) i uruchom: gnome-extensions enable emoxidize@hakergeniusz",
        "Install guide" => "Poradnik instalacji",
        "● Not installed" => "● Niezainstalowane",
        "● Installed" => "● Zainstalowane",
        "Behavior" => "Zachowanie",
        "Multi-emoji mode" => "Tryb wielu emoji",
        "Select multiple emojis consecutively before pasting" => "Wybierz wiele emoji z rzędu przed wklejeniem",
        "Paste delay (ms)" => "Opóźnienie wklejenia (ms)",
        "Time to wait after the last emoji selection before pasting" => "Czas oczekiwania po ostatnim wyborze emoji przed wklejeniem",
        "Appearance" => "Wygląd",
        "Skin tone" => "Kolor skóry",
        "Default skin tone used for emojis that support it" => "Domyślny kolor skóry dla emoji, które go obsługują",
        "Columns" => "Kolumny",
        "Number of columns in the emoji grid" => "Liczba kolumn w siatce emoji",
        "System" => "System",
        "Run in background" => "Uruchamiaj w tle",
        "Keep the app running after closing for faster startup" => "Pozostaw aplikację działającą po zamknięciu dla szybszego uruchamiania",
        "Keyboard shortcut" => "Skrót klawiaturowy",
        "Add this command to your system's keyboard settings to open Emoxidize with a shortcut" => "Dodaj to polecenie do ustawień klawiatury systemu, aby otwierać Emoxidize skrótem",
        "Copy command" => "Kopiuj polecenie",
        _ => return None,
    })
}

fn de(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Recents" => "Zuletzt verwendet",
        "Smileys" => "Smileys",
        "People" => "Menschen",
        "Animals" => "Tiere",
        "Food" => "Essen",
        "Travel" => "Reisen",
        "Activities" => "Aktivitäten",
        "Objects" => "Objekte",
        "Symbols" => "Symbole",
        "Flags" => "Flaggen",
        "Preferences" => "Einstellungen",
        "Search emojis..." => "Emojis suchen…",
        "Close" => "Schließen",
        "Extension" => "Erweiterung",
        "Paste automatically" => "Automatisch einfügen",
        "Paste the selected emoji directly into the focused window (requires the GNOME Shell extension)" => "Das ausgewählte Emoji direkt in das fokussierte Fenster einfügen (erfordert die GNOME-Shell-Erweiterung)",
        "GNOME Shell Extension" => "GNOME-Shell-Erweiterung",
        "Ships with the emoxidize packages; install the extension (see the project README) and run: gnome-extensions enable emoxidize@hakergeniusz" => "Wird mit den emoxidize-Paketen ausgeliefert; installiere die Erweiterung (siehe Projekt-README) und führe aus: gnome-extensions enable emoxidize@hakergeniusz",
        "Install guide" => "Installationsanleitung",
        "● Not installed" => "● Nicht installiert",
        "● Installed" => "● Installiert",
        "Behavior" => "Verhalten",
        "Multi-emoji mode" => "Multi-Emoji-Modus",
        "Select multiple emojis consecutively before pasting" => "Mehrere Emojis hintereinander auswählen, bevor eingefügt wird",
        "Paste delay (ms)" => "Einfügeverzögerung (ms)",
        "Time to wait after the last emoji selection before pasting" => "Wartezeit nach der letzten Emoji-Auswahl vor dem Einfügen",
        "Appearance" => "Erscheinungsbild",
        "Skin tone" => "Hautton",
        "Default skin tone used for emojis that support it" => "Standard-Hautton für Emojis, die dies unterstützen",
        "Columns" => "Spalten",
        "Number of columns in the emoji grid" => "Anzahl der Spalten im Emoji-Raster",
        "System" => "System",
        "Run in background" => "Im Hintergrund ausführen",
        "Keep the app running after closing for faster startup" => "App nach dem Schließen laufen lassen, um schneller zu starten",
        "Keyboard shortcut" => "Tastaturkürzel",
        "Add this command to your system's keyboard settings to open Emoxidize with a shortcut" => "Füge diesen Befehl in den Tastatureinstellungen deines Systems hinzu, um Emoxidize mit einem Kürzel zu öffnen",
        "Copy command" => "Befehl kopieren",
        _ => return None,
    })
}

fn fr(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Recents" => "Récents",
        "Smileys" => "Smileys",
        "People" => "Personnes",
        "Animals" => "Animaux",
        "Food" => "Nourriture",
        "Travel" => "Voyages",
        "Activities" => "Activités",
        "Objects" => "Objets",
        "Symbols" => "Symboles",
        "Flags" => "Drapeaux",
        "Preferences" => "Préférences",
        "Search emojis..." => "Rechercher des emojis…",
        "Close" => "Fermer",
        "Extension" => "Extension",
        "Paste automatically" => "Coller automatiquement",
        "Paste the selected emoji directly into the focused window (requires the GNOME Shell extension)" => "Coller l’emoji sélectionné directement dans la fenêtre active (nécessite l’extension GNOME Shell)",
        "GNOME Shell Extension" => "Extension GNOME Shell",
        "Ships with the emoxidize packages; install the extension (see the project README) and run: gnome-extensions enable emoxidize@hakergeniusz" => "Fournie avec les paquets emoxidize ; installez l’extension (voir le README du projet) puis exécutez : gnome-extensions enable emoxidize@hakergeniusz",
        "Install guide" => "Guide d’installation",
        "● Not installed" => "● Non installée",
        "● Installed" => "● Installée",
        "Behavior" => "Comportement",
        "Multi-emoji mode" => "Mode multi-emoji",
        "Select multiple emojis consecutively before pasting" => "Sélectionnez plusieurs emojis consécutivement avant de coller",
        "Paste delay (ms)" => "Délai de collage (ms)",
        "Time to wait after the last emoji selection before pasting" => "Temps d’attente après la dernière sélection d’emoji avant le collage",
        "Appearance" => "Apparence",
        "Skin tone" => "Teint de peau",
        "Default skin tone used for emojis that support it" => "Teint de peau par défaut pour les emojis qui le prennent en charge",
        "Columns" => "Colonnes",
        "Number of columns in the emoji grid" => "Nombre de colonnes dans la grille d’emojis",
        "System" => "Système",
        "Run in background" => "Exécuter en arrière-plan",
        "Keep the app running after closing for faster startup" => "Garder l’application active après la fermeture pour un lancement plus rapide",
        "Keyboard shortcut" => "Raccourci clavier",
        "Add this command to your system's keyboard settings to open Emoxidize with a shortcut" => "Ajoutez cette commande aux paramètres clavier de votre système pour ouvrir Emoxidize avec un raccourci",
        "Copy command" => "Copier la commande",
        _ => return None,
    })
}

fn es(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Recents" => "Recientes",
        "Smileys" => "Caras",
        "People" => "Personas",
        "Animals" => "Animales",
        "Food" => "Comida",
        "Travel" => "Viajes",
        "Activities" => "Actividades",
        "Objects" => "Objetos",
        "Symbols" => "Símbolos",
        "Flags" => "Banderas",
        "Preferences" => "Preferencias",
        "Search emojis..." => "Buscar emojis…",
        "Close" => "Cerrar",
        "Extension" => "Extensión",
        "Paste automatically" => "Pegar automáticamente",
        "Paste the selected emoji directly into the focused window (requires the GNOME Shell extension)" => "Pegar el emoji seleccionado directamente en la ventana enfocada (requiere la extensión de GNOME Shell)",
        "GNOME Shell Extension" => "Extensión GNOME Shell",
        "Ships with the emoxidize packages; install the extension (see the project README) and run: gnome-extensions enable emoxidize@hakergeniusz" => "Incluida en los paquetes de emoxidize; instala la extensión (consulta el README del proyecto) y ejecuta: gnome-extensions enable emoxidize@hakergeniusz",
        "Install guide" => "Guía de instalación",
        "● Not installed" => "● No instalada",
        "● Installed" => "● Instalada",
        "Behavior" => "Comportamiento",
        "Multi-emoji mode" => "Modo multi-emoji",
        "Select multiple emojis consecutively before pasting" => "Selecciona varios emojis seguidos antes de pegar",
        "Paste delay (ms)" => "Retraso de pegado (ms)",
        "Time to wait after the last emoji selection before pasting" => "Tiempo de espera tras la última selección de emoji antes de pegar",
        "Appearance" => "Apariencia",
        "Skin tone" => "Tono de piel",
        "Default skin tone used for emojis that support it" => "Tono de piel predeterminado para los emojis que lo admiten",
        "Columns" => "Columnas",
        "Number of columns in the emoji grid" => "Número de columnas en la cuadrícula de emojis",
        "System" => "Sistema",
        "Run in background" => "Ejecutar en segundo plano",
        "Keep the app running after closing for faster startup" => "Mantener la aplicación en ejecución tras cerrarla para un inicio más rápido",
        "Keyboard shortcut" => "Atajo de teclado",
        "Add this command to your system's keyboard settings to open Emoxidize with a shortcut" => "Añade este comando a la configuración de teclado de tu sistema para abrir Emoxidize con un atajo",
        "Copy command" => "Copiar comando",
        _ => return None,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn trf_substitutes_in_order() {
        assert_eq!(fill("{} items", &["3".into()]), "3 items");
        assert_eq!(fill("nothing here", &["x".into()]), "nothing here");
    }

    #[test]
    fn english_passthrough() {
        set_for_tests(Lang::English);
        assert_eq!(tr("Recents"), "Recents");
    }

    #[test]
    fn tables_have_close_entry() {
        assert_eq!(pl("Close"), Some("Zamknij"));
        assert_eq!(de("Close"), Some("Schließen"));
        assert_eq!(fr("Close"), Some("Fermer"));
        assert_eq!(es("Close"), Some("Cerrar"));
    }
}
