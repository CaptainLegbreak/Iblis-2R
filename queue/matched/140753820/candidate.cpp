struct Callback { void (*fn)(void*); void* arg; };
struct Obj { void* v; Callback cb; };

// 0x0000000140753820
bool sub_0000000140753820(Obj* o)
{
    Callback cb = o->cb;
    cb.fn(cb.arg);
    return true;
}
