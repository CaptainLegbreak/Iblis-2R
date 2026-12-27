struct Inner { void* a; void* b; union { void* c; int n; }; };
// An empty growable block: the size and the count are cleared again after the storage.
struct Mem : Inner { Mem() : Inner() { b = 0; n = 0; } };
struct Obj { char tag; Mem in; Obj(); };
// 0x00000001404B0B50
Obj::Obj() : tag(2) {}