# 0x14134EF10
EQUAL. Destructor body of a two-base object: sets both vtables, frees the owned strings at +0xE0 and +0xC0 (the second also nulled), releases the shared reference at +0xB8, frees the string at +0x88, clears the two inline-or-heap callables at +0x48 and +0x20, drops the weak reference at +0x18 and restores the second base's vtable.
The first string must be released through an inline String destructor; written out, MSVC hoists its capacity test above the vtable stores.
