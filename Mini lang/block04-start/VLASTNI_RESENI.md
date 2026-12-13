# Blok 4 – vlastní řešení

## Přiložené příklady

`python3 overit.py --prekladac build/minic`

Výsledky všech sedmi příkladů odpovídaly očekávání. První tři skončily s kódem `0` a prázdným `stderr`. U ostatních byl kód `1`, prázdný `stdout` a uvedená chyba na `stderr`.

- Výstup `values.mini`

  ```text
  7
  2.5
  Mini language
  true
  true
  false
  true
  false
  true
  ```

- Výstup `operators.mini`

  ```text
  10
  6
  16
  4
  false
  true
  true
  true
  true
  true
  ```

- Výstup `short_circuit.mini`

  ```text
  false
  true
  1
  2
  3
  ```

- `bad_type.mini` vypsal `runtime: operator '+' expects two numbers or two strings`
- `zero.mini` vypsal `runtime: division by zero`
- `type_before_zero.mini` vypsal `runtime: left operand of '/' must be number`
- `right_type_error.mini` vypsal `runtime: right operand of '-' must be number`

## Vlastní příklad

`./build/minic run vlastni-priklady/right_comparison_type_error.mini`

Výraz `42 < "42"` podle očekávání vyvolal chybu `runtime: right operand of '<' must be number` na `stderr`. Program skončil s návratovým kódem `1` a prázdným `stdout`.

## Výsledky operací podle druhů operandů

Řádky označují levý operand, sloupce pravý operand.

### Sčítání a spojování řetězců (`+`)

| Levý / pravý | `nil` | Číslo | Logická hodnota | Řetězec |
|---|---|---|---|---|
| `nil` | chyba | chyba | chyba | chyba |
| Číslo | chyba | součet jako `double` | chyba | chyba |
| Logická hodnota | chyba | chyba | chyba | chyba |
| Řetězec | chyba | chyba | chyba | spojení řetězců |

Každá nepřípustná dvojice vyvolá chybu `operator '+' expects two numbers or two strings`.

### Dělení (`/`)

| Levý / pravý | `nil` | Číslo | Logická hodnota | Řetězec |
|---|---|---|---|---|
| `nil` | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo |
| Číslo | chybný typ vpravo | podíl jako `double` při nenulovém děliteli | chybný typ vpravo | chybný typ vpravo |
| Logická hodnota | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo |
| Řetězec | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo | chybný typ vlevo |

Kontroly typů probíhají zleva doprava. Diagnostika je podle operandu `left operand of '/' must be number` nebo `right operand of '/' must be number`. Pokud jsou oba operandy čísla, dělení hodnotou `+0.0` nebo `-0.0` vyvolá chybu `division by zero`.

### Rovnost (`==`)

| Levý / pravý | `nil` | Číslo | Logická hodnota | Řetězec |
|---|---|---|---|---|
| `nil` | `true` | `false` | `false` | `false` |
| Číslo | `false` | podle hodnot | `false` | `false` |
| Logická hodnota | `false` | `false` | podle hodnot | `false` |
| Řetězec | `false` | `false` | `false` | podle hodnot |

Při porovnání podle hodnot je výsledek `true`, pokud se hodnoty shodují, jinak `false`.

## Vysvětlení

Při `check` resolver ověřuje, že použitá jména mají dostupnou deklaraci. Při `run` funkce `applyBinary` kontroluje typy hodnot operandů. `true == 1` vrací `false`, protože porovnává `bool` s `double`. `1 / 2` vrací `0.5`, protože Mini dělí dvě hodnoty typu `double`. `and` a `or` někdy pravý operand přeskočí, ale při volání `applyBinary` by se oba operandy vyhodnotily předem.
