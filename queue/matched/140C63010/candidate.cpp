
struct Vtbl_140C63010 { void* f0; void* (*f1)(void*); };

struct Owner_140C63010 { char pad[0x40]; void* tagged; };

// 0x0000000140C63010
void* sub_0000000140C63010(Owner_140C63010* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_140C63010**>(p))->f1(p);
}
