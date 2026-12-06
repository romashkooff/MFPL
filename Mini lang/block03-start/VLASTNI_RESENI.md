# Blok 3 – vlastní řešení

## Příklad

```sh
./build/minic run vlastni-priklady/return_value.mini
```

`return getValue();` zavolá `getValue` jednou. Funkce vypíše `10` a vrátí `42`. Funkce `main` pak vypíše vrácenou hodnotu. Výstup je:

```
10
42
```

## Podmínka ve vnořeném cyklu

```sh
./build/minic cpp priklady/03_nested_loops.mini
./build/minic run priklady/03_nested_loops.mini
```

V C++ je porovnání uvnitř každého `while (true)`. Po každém updatu se při dalším průchodu cyklem použije nová hodnota `i` nebo `j`. Kdyby byla podmínka před cyklem, při dalších iteracích by se používal stejný výsledek. Výstup je:

```
0
1
10
11
```

## Return před updatem

```sh
./build/minic cpp priklady/06_return_before_update.mini
./build/minic run priklady/06_return_before_update.mini
```

V C++ je `return` v blocku uvnitř cyklu. Ukončí celou funkci dřív, než dojde na volání `update`, takže se `99` nevypíše. Výstup je: `42`.
