
struct Vtbl_141088910 { void* f0; void* (*f1)(void*); };

struct Owner_141088910 { char pad[0x8]; void* tagged; };

// 0x0000000141088910
void* sub_0000000141088910(Owner_141088910* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_141088910**>(p))->f1(p);
}
