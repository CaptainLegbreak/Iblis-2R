
struct Vtbl_140CE39D0 { void* f0; void* (*f1)(void*); };

struct Owner_140CE39D0 { char pad[0x40]; void* tagged; };

// 0x0000000140CE39D0
void* sub_0000000140CE39D0(Owner_140CE39D0* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_140CE39D0**>(p))->f1(p);
}
