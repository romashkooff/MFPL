# Řešení týdne Mini 2: generování příkazů

Referenční řešení **domácí úlohy** k příslušnému bloku kurzu. Použijte je
k porovnání po vlastní implementaci. [ZADANI.md](ZADANI.md) je stejný
kontrakt jako ve studentském startu; popis nedoplněnosti v něm se vztahuje
k výchozí verzi.

Hotová metoda `FunctionEmitter::emitStatement` je v
[src/codegen.cpp](src/codegen.cpp). Vytváří C++ text pro jeden uzel příkazu
a jeho potomky. Parser, přepis `for`, kontrola jmen a generování výrazů
jsou již hotové. Metoda sama žádný program Mini nespouští.

## Základní invariant

Když metoda skončí, ve výstupním proudu je kód zachovávající význam
zadaného příkazu. Každý požadovaný výraz se emituje právě jednou na místě,
kde se má později vyhodnotit. `emitExpression` vrací název dočasné hodnoty;
`writeLine` zapíše její použití s daným odsazením.

Rozlišení větví pomocí `std::get_if` neurčuje tok uživatelského programu:
probíhá při překladu. Podmínka programu se vyhodnotí až v generovaném C++.

## Jednoduché příkazy

- Návrat: emituje se výraz a poté C++ `return` s jeho dočasnou hodnotou.
- Výpis: emituje se výraz a jedno volání `mini::printValue`.
- Deklarace: po vyhodnocení inicializátoru vznikne `mini::Value` se jménem
  odvozeným z `resolved_id`. `[[maybe_unused]]` umožní platnou nepoužitou
  lokální proměnnou bez varování překladače.
- Přiřazení: po výpočtu pravé strany se zapíše do již existujícího
  generovaného jména. Nevytváří se nová deklarace.
- Výrazový příkaz: výpočet se provede a jeho výsledek se zahodí pomocí
  převodu na `void`. Pozorovatelné účinky volání tím zůstávají zachované.

Původní názvy Mini nejsou vhodná C++ jména proměnných: dva různé rozsahy
mohou obsahovat stejné jméno. Dodaný `generatedVariableName` proto používá
ID přidělené resolverem.

## Větvení a bloky

Pro `IfStatement` se vytvoří kód podmínky a následně C++ `if` s kontrolou
`mini::requireBool(..., "if condition")`. Obě větve jsou ve výstupním
textu, ale za běhu se vykoná jen vybraná. Chybějící větev `else` se
negeneruje.

`emitBlockContents` vypíše obsah již očekávaného bloku, nikoli jeho
vnější závorky. Tam, kde závorky tvoří `if` nebo smyčka, je tedy nevytváří
podruhé. Samostatný `BlockStatement` naopak musí vlastní závorky vytvořit
a uvnitř zavolat `emitStatement` pro každý vnořený příkaz. Tím se zachová
blokový rozsah při pozdějším běhu C++.

## Proč je podmínka uvnitř smyčky

Po loweringu je `for` reprezentovaný blokem s inicializátorem a interním
`WhileStatement`. Metoda generuje C++ `while (true)`; **uvnitř** emituje
výpočet podmínky, její booleovskou kontrolu a při nepravdě `break`.
Následuje již připravené tělo, ve kterém lowering umístil aktualizaci
za vlastní tělo původní smyčky.

Kdyby výpočet podmínky vznikl před `while`, opakovaně by se používala
jedna stará hodnota. Smyčka by například neskončila po změně počitadla.
Kontext kontroly je `for condition`: jde o chybu podmínky původního Mini
příkazu, nikoli o existenci zdrojového příkazu `while` v Mini.

Generovaný C++ `return` uvnitř těla opustí funkci ihned. Proto už neproběhne
aktualizace za tělem ani další příkazy funkce. Není třeba simulovat návrat
pomocí příznaku nebo další podmínky.

Pokud do generátoru doputuje `ForStatement`, jde o chybu přípravy AST.
Metoda ji odmítne jako `for statement reached code generation before lowering`.
Nepokouší se zde potají vytvořit druhou implementaci loweringu.

## Ověření řešení

Z kořene tohoto balíčku:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
./build/minic lower priklady/03_nested_loops.mini
./build/minic cpp priklady/03_nested_loops.mini
./build/minic run priklady/03_nested_loops.mini
./build/minic run priklady/06_return_before_update.mini
```

V prvním výpisu najděte interní smyčky; ve druhém opakovaně vyhodnocovanou
podmínku. První `run` vypíše `0`, `1`, `10`, `11`; druhý pouze `42`.
Výpis `99` by dokazoval chybné provedení aktualizace po návratu.

Dále ověřte nulový počet iterací, stínění řídicí proměnné, nevybranou
větev s běhově chybným výrazem a výrazový příkaz s účinkem. Úspěšný `check`
u neboolovské podmínky je správný: její druh se ověří až při `run`.
Úplný seznam příkladů a očekávání je v [ZADANI.md](ZADANI.md).

## Přechod na poslední týden

Další projekt už má hotové generování příkazů i celou zdrojovou syntaxi
Mini. Studentská práce se přesune do běhové vrstvy. Nový balíček dočasně
vyjme deset aritmetických a porovnávacích operací jako jednu funkci.
To není zpětná změna chování tohoto hotového řešení.

## Souhrnná automatická kontrola

Pokud máte Python 3.10 nebo novější, po sestavení spusťte:

```sh
python3 overit.py --prekladac build/minic
```

Přepínač `--vychozi` sem nepatří: ověřuje očekávanou nedoplněnost
studentského základu, nikoli správnost hotového řešení. Úspěšný běh
přiložených příkladů doplňte vlastními případy a vysvětlením invariantu.
