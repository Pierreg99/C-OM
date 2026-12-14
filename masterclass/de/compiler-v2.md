
# Compiler-Engineering II: Typen und IR

**Ziel:** Unveränderliche Integer-Variablen, Namensauflösung, Typprüfung und eine typisierte Zwischendarstellung verstehen.

```text
let base: i32 = 6;
let factor: i32 = 7;
print base * factor;
print -base;
```
Für C## ersetzt du print durch say. Jede Variable wird vor ihrer Verwendung definiert. Der Compiler berechnet zulässige Werte zur Compile-Zeit, weist jedem Namen einen eindeutigen Zielnamen zu und erzeugt C- oder C#-Code.

1. Erzeuge C-Code mit dem Befehl aus [Compiler-Dokumentation](../../experimental/README.md).
2. Wiederhole mit --emit-ir. Vergleiche die Typen, Zeilen und berechneten Werte.
3. Ergänze einen undefinierten Namen, eine doppelte Deklaration und einen Überlauf. Jeder Fehler muss mit einer Zeilennummer abgelehnt werden.
4. Kompiliere den gültigen C-Code mit -Wall -Wextra -Werror. Erwartet: 42 und -6.
5. Starte die Tests: python3 -m unittest discover -s tests -p 'test_*.py'.

**Grenzen:** Kein allgemeiner Sprachstandard, keine Schleifen, kein Laufzeitinput, keine native Maschinenkode-Erzeugung.
