# 0x140620D50

Clears an entity component (entt pool from 0x1405A6DB0, 0x38-byte components): if it holds an intrusive shared object (+0x30, 16-bit count at +0x28) a counted copy is passed to 0x14061CB20 with the pools singleton, then the object reference is released (Destroy(0) and free to the pools allocator at +0x1A8 when last) and the std::shared_ptr at +0x20/+0x28 is reset.

The pools pointer is fetched before the copy is made (separate statement). 0x14061CB20 is declared taking the reference by value (callee-destroyed temporary), noted with iblis: differs against the tree prototype that takes a reference.
