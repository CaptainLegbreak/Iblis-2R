# 0x1412A7FB0

Destructor body: sets the class vtable, tidies the wide string at 0x40 and the narrow string at 0x20, then asks the holder at 0x18 for an object and deletes it.

- The string tidies must be member functions of their own string structs; written inline in the function body, MSVC reorders the zeroing stores and the vtable store.
