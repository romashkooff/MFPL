# Domácí úloha — týden Mini 3 / blok 4 — význam binárních operací

Tato samostatná domácí úloha navazuje na blok nad kapitolami 10–12.
V hodině se probírá teorie; funkci implementujete doma ve vlastní kopii
nového `block04-start`. Termín a způsob odevzdání určí vyučující.
`block04-solution` je reference k porovnání po vlastní práci.

Implementuj **celou funkci `applyBinary`** v
[`runtime/mini_runtime.hpp`](runtime/mini_runtime.hpp). Jde o C++ runtime jazyka Mini,
nikoli o program psaný v Mini. Vzorové řešení má 61 neprázdných řádků.

Tento nový výchozí projekt dočasně vyjímá **všech deset** běžných
aritmetických a porovnávacích binárních operací. Patří sem i součet čísel,
odčítání, násobení a porovnání, které fungovaly v předchozím týdnu Mini.
Úkolem tedy není doplnit jen nově podporované dělení a spojování řetězců.
Zdrojová syntaxe a generátor jsou hotové; obnovujete úplný význam operací
v jednom místě runtime.

## Připravené rozhraní

```cpp
inline Value applyBinary(BinaryValueOp operation,
                         const Value &left, const Value &right);
```

`Value` je `variant<monostate,double,bool,string>`. Enum má deset hodnot
`Add`, `Subtract`, `Multiply`, `Divide`, `Less`, `LessEqual`, `Greater`,
`GreaterEqual`, `Equal`, `NotEqual`. Pomocník
`requireNumber(value, context)` vrací číslo nebo vyvolá `RuntimeError`
s textem `context + " must be number"`. Adaptéry jako `addValues`
a `divideValues` jsou dodané; nezapisuj do nich řešení.

Operandy jsou již vyhodnocené hodnoty. Pořadí jejich vyhodnocení zleva
doprava zajišťuje generátor, nikoli tato funkce. `and`/`or` zde nejsou:
jejich pravý operand se někdy vůbec nevyhodnotí. Unární operace,
`requireBool`, tisk a reprezentace hodnot jsou hotové.

## Přesný kontrakt

| Operace | Přípustné hodnoty | Výsledek |
|---|---|---|
| `Add` | dvě čísla nebo dva řetězce | součet nebo spojení |
| `Subtract`, `Multiply` | dvě čísla | rozdíl nebo součin |
| `Divide` | dvě čísla, druhé není nula | podíl jako `double` |
| čtyři uspořádání | dvě čísla | `bool` |
| rovnost a nerovnost | jakékoli dvě hodnoty | `bool`; odlišné druhy jsou nerovné; `nil == nil` |

Žádné implicitní převody. Pro vadné `+` vyvolej přesně
`operator '+' expects two numbers or two strings`. U ostatních číselných
operací zkontroluj nejprve levý a pak pravý operand; kontext je například
`left operand of '<='` a `right operand of '<='`. Teprve po kontrole obou
čísel testuj dělitele. `+0.0` i `-0.0` způsobí `division by zero`.
Rovnost variant má požadované pravidlo různých druhů; nesnaž se ji nejprve
převést na čísla. Vnitřní neplatná hodnota enumu má skončit
`unsupported binary operation` (není to nová syntaxe Mini).

Vzor: `"x" / 0` musí selhat kontrolou levého typu, ne kontrolou nuly.
Chybový text je obsah výjimky; generovaný program při běhu přidává prefix
`runtime: `. Chyba vrací návratový kód 1.

## Postup práce

1. Napiš tabulku všech 4 × 4 dvojic druhů pro součet, podíl a rovnost.
2. Navrhni větve podle operace. U součtu rozliš dvě přípustné dvojice druhů.
3. Zajisti výsledek i chybu každé větve, pořadí kontrol a zákaz konverzí.
4. Nahraď celé TODO tělo. Enum, adaptéry a ostatní helpery zachovej.
5. Spusť úspěšné i chybové příklady; potom vysvětli, proč zkrácené logické
   operace nemohou být řešeny stejným rozhraním se dvěma hotovými hodnotami.

## Spuštění uvnitř tohoto balíčku

Příkazy spouštějte vedle `CMakeLists.txt`. Potřebujete CMake alespoň 3.20
a překladač C++17. U vícekonfiguračního generátoru může být cesta
`build/Debug/minic.exe`. Nativní ověření těchto podkladů probíhá na macOS.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
./build/minic check priklady/values.mini
./build/minic run priklady/values.mini
```

`check` je úspěšný a tichý i před doplněním. `run` před doplněním skončí
`TODO BLOCK04: implement applyBinary` při první skutečně provedené binární
operaci. Výpis literálu, unární operace nebo plně zkrácený výraz mohou
fungovat už ve startu; tím se funkce netestuje. Po změně hlavičky se runtime
načte při dalším překladu generovaného C++ příkazem `run`.

Po dokončení má `values.mini` vypsat:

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

Spusť také `short_circuit.mini`: očekávej `false`, `true`, `1`, `2`, `3`
na samostatných řádcích. První dva výrazy nesmějí spustit dělení nulou;
poslední součet musí vyhodnotit volání zleva doprava právě jednou.

`operators.mini` procvičuje všech deset operací v pořadí uvedeném níže.
Jednotlivé výsledky jsou na samostatných řádcích:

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

Soubor tedy ověřuje postupně `+`, `-`, `*`, `/`, `<`, `<=`, `>`, `>=`,
`==` a `!=`. Nenahrazuje kontrolu různých druhů hodnot v `values.mini`.

Samostatné chybové programy jsou v následující tabulce. Každý má skončit
s prázdným stdout, návratovým kódem 1 a diagnostikou s prefixem `runtime: `.

| Soubor | Jádro očekávané diagnostiky | Ověřované pravidlo |
|---|---|---|
| `bad_type.mini` | `operator '+' expects two numbers or two strings` | Součet odmítne nesourodé druhy. |
| `zero.mini` | `division by zero` | Dělitel nesmí být nula. |
| `type_before_zero.mini` | `left operand of '/' must be number` | Druh levého operandu se kontroluje před nulou. |
| `right_type_error.mini` | `right operand of '-' must be number` | Také pravý operand `1 - "x"` musí být číslo. |

## Odevzdání a obhajoba

Odevzdej upravený soubor `runtime/mini_runtime.hpp` se změnou pouze
v jediné funkci `applyBinary`, výsledky příkladů a vlastní negativní test pravého
operandu s jinou operací než v dodaném `right_type_error.mini`.
Vysvětli rozdíl mezi statickou kontrolou jmen a dynamickou
kontrolou hodnot, proč `true == 1` není pravda a proč `1 / 2` není nula.
Ve startu bylo záměrně odebráno všech deset aritmetických a porovnávacích
binárních operací; zkrácené `and`/`or` jsou hotové. Předchozí funkční
blok 3 se tím zpětně nemění. Po dokončení vlastní práce porovnej s `block04-solution`.

Podklad: jazykový kontrakt Mini 1.0, oddíly 4–5, a původní runtime
autora jazyka Karla Šafra. Pravidla nutná pro úlohu jsou úplně uvedena
v tomto zadání a v místních zdrojích. Tato funkce je výukové sjednocení
původních deseti pomocných funkcí.

## Kontrola před odevzdáním domácí úlohy

- Odevzdávaná změna je omezena na předepsanou třídu, metodu nebo funkci.
  Okolní připravená infrastruktura a `balicek.json` zůstávají zachované.
- Projekt jde sestavit a dodané příklady mají přesně uvedené výsledky,
  včetně očekávaných chyb. Výchozí TODO už při jejich spuštění nenastává.
- Přiložte vlastní příklad či příklady a vysvětlení požadované v oddílu
  o odevzdání. Zapište příkazy, očekávané i skutečné výsledky; samotný
  screenshot úspěšného sestavení neprokazuje správnost řešení.
- Odevzdávejte upravený zdrojový soubor, vlastní `.mini` příklady a stručný
  text výsledků. Build adresář ani spustitelné soubory nejsou potřeba.

## Jazyk dokumentace a technických výstupů

Zadání, vysvětlení a pokyny jsou česky. Názvy funkcí, druhů uzlů,
příkazy `minic` a klíčová slova Mini jsou součástí rozhraní a nepřekládají se.
Přesné původní diagnostiky jsou uvedené spolu s českým vysvětlením,
aby šlo očekávanou chybu porovnat se skutečným výstupem.

## Volitelná automatická kontrola

Přiložený český ověřovač vyžaduje Python 3.10 nebo novější. Pro sestavení
překladače ani ruční příkazy výše není Python potřebný. Před doplněním
studentské části lze ověřit, že výchozí projekt hlásí očekávané TODO:

```sh
python3 overit.py --prekladac build/minic --vychozi
```

Po doplnění a novém sestavení spusťte kontrolu řešení:

```sh
python3 overit.py --prekladac build/minic
```

Režim `--vychozi` je kontrola nedoplněné studentské verze; úspěch v tomto
režimu není úspěchem řešení. V balíčku s hotovým řešením jej nepoužívejte.
Kontrola řešení spouští příklady z `priklady/` a porovnává jejich výstupy
s `priklady/cases.json`. Záporný příklad uspěje právě tehdy, když program
skončí očekávanou chybou. Vlastní testy a vysvětlení nenahrazuje.
