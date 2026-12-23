
## 2r-l39k (claude), 2026-12-23 21:36:48Z

A lambda's operator() (closure: &packet, &count, &missiles array pointer, &source unit, &target unit; arg = client):
memset the 5 x 0x43-byte entries, for each missile the client's rooms see (0x140408200) fill an entry, then send
with 0x14035E560. Entry layout is in the best source. Getters: unit id `if (!p) return -1; return id;`, type
`if (!p) return 6; return type;`; source/target blocks as if/else (-1, 6 in the else). TargetX inline with
asserts (pUnit, type != 5), TargetY called (0x14027DAD0) for the compare but inline for the byte offset.
Left: rbp/rsi swapped (packet base vs zero register) through the whole body, plus the two `&data->+0x30/+0x34`
pointer getters lay out their null paths differently (original jumps straight to the next getter's data load).

## 2r-l39k (claude), 2026-12-23 22:07:23Z

A lambda's operator() (closure: &packet, &count, &missiles array pointer, &source unit, &target unit; arg = client):
memset the 5 x 0x43-byte entries, for each missile the client's rooms see (0x140408200) fill an entry, then send
with 0x14035E560. Entry layout is in the best source. Getters: unit id `if (!p) return -1; return id;`, type
`if (!p) return 6; return type;`; source/target blocks as if/else (-1, 6 in the else). TargetX inline with
asserts (pUnit, type != 5), TargetY called (0x14027DAD0) for the compare but inline for the byte offset.
Left: rbp/rsi swapped (packet base vs zero register) through the whole body, plus the two `&data->+0x30/+0x34`
pointer getters lay out their null paths differently (original jumps straight to the next getter's data load).
2r-l39k second pass: getters for current frame, level and the +0x3C/+0x38 values in the form
`if (!p || p->type != 3) return 0; data = p->data; if (!data) return 0; return data->x;`, the two +0x30/+0x34
pointer getters in the positive nested form, fixed the rbp/rsi swap. Left (equiv.py: 1 instruction only in the
original): the original loads the unit type into ecx (not eax) before the +0x30/+0x34/+0x3C getters, which lets it
hoist `mov eax, esi` (0) above the +0x3C getter's type test.
