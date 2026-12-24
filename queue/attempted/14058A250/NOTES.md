
## 2r-cz7q (claude), 2026-12-20 13:27:47

Constructor of 5 slots of 0x48 bytes (+0 pointer, +8 u16 type defaulting to 0x3008, +0x10..+0x28 qwords, +0x30 int,
+0x38/+0x40 qwords, all zero), then types set to 0x3007, 0x3000, 0x3006, 0x3002, 0x3001.
The original keeps the default 0x3008 stores (imm16 `mov word`) before the overrides and uses two zero registers
(eax for the +0 pointers, edx for the rest). Ours drops the dead defaults, writes the overrides through `mov eax,imm;
mov word,ax`, and uses one zero register. Something in the original's types stops dead-store elimination (a
different type/layout for the slots or the override path). Tried a Handle wrapper for +0 and value-init forms.
