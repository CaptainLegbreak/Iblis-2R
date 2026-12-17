
## 2r-mkh0 (esk), 2026-12-17 00:29:25

Authenticated original compatibility runner, recovered pages excluded. Labelled volatile staged-vtable/individual-field construction159B, but first LEA vtable address follows first DWORD store instead of preceding both DWORD stores; reloc comparison fails due instruction displacement, no fake address masking. Initial ordinaryn2C/n30 merged intoQWORD157B; volatile fields prevent merge. Inline base helper and explicit vtable formal flat; removed inert helpers. All other observed initialization stages/fields represented. Need actual base-constructor/value-type IR for first scheduling difference; no padding/invented uses.
