
struct Vtbl_14110CCD0 { void* f0; void* (*f1)(void*); };

struct Owner_14110CCD0 { char pad[0x8]; void* tagged; };

// 0x000000014110CCD0
void* sub_000000014110CCD0(Owner_14110CCD0* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_14110CCD0**>(p))->f1(p);
}
