
## 2r-8osc (claude), 2026-12-23 10:33:46Z

Takes an option's value from its widget (slider, radio, dropdown, number box or toggle), stores it through the setting's two callables and runs the row's two.
Everything else is equal. Tried for the byte: bool, unsigned/signed char, enum of a byte, bit field, union, array of one, struct returned by value (with a constructor it goes
to the stack), references, |=, ++, inverted flag, goto to one return, out parameter of a forced inline: all are threaded, so each early exit gets its own `xor al, al; ret`.
