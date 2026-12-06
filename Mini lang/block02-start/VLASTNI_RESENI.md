# Blok 2 – vlastní řešení

## Úspěšný příklad

```sh
./build/minic run vlastni-priklady/outer_variable.mini
```

Při `outerValue = innerValue;` resolver hledá obě jména od aktuálního scope směrem ven. Obě najde ve vnějších blocích. Očekávaný výstup je `42`. Výstup při spuštění odpovídá.

## Neúspěšný příklad

```sh
./build/minic check vlastni-priklady/unknown_variable.mini
```

`blockValue` má scope jen v prvním bloku. Druhý block k ní nemá přístup, takže resolver přiřazení odmítne. Kontrola podle očekávání skončí s kódem `1` a chybou `resolve: unknown variable 'blockValue'`.

## Shadowing v inicializátoru

```sh
./build/minic check priklady/05_self_initializer.mini
```

U `var x = x;` resolver nejdřív přidá vnitřní `x` do aktuálního scope. Když pak hledá `x` na pravé straně, najde nejdřív tu vnitřní. Ta už stíní vnější `x`, ale ještě není inicializovaná. Kontrola skončí s kódem `1` a chybou `resolve: cannot read variable 'x' in its own initializer`.
