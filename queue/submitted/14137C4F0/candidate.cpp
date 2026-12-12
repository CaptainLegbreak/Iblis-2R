
struct Vtbl_14137C4F0 { void* f0; void* (*f1)(void*); };

struct Owner_14137C4F0 { char pad[0x10]; void* tagged; };

// 0x000000014137C4F0
void* sub_000000014137C4F0(Owner_14137C4F0* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_14137C4F0**>(p))->f1(p);
}
