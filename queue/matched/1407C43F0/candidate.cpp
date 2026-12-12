struct Callback { void (*fn)(void*); void* arg; };
struct Obj { void* v; Callback cb; };

// 0x00000001407C43F0
bool sub_00000001407C43F0(Obj* o)
{
    Callback cb = o->cb;
    cb.fn(cb.arg);
    return true;
}
