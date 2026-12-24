
struct Vtbl_1412EDCA0 { void* f0; void* (*f1)(void*); };

struct Owner_1412EDCA0 { char pad[0x10]; void* tagged; };

// 0x00000001412EDCA0
void* sub_00000001412EDCA0(Owner_1412EDCA0* pThis)
{
    void** p = &pThis->tagged;
    if (*reinterpret_cast<unsigned char*>(p) & 1)
        p = reinterpret_cast<void**>(reinterpret_cast<unsigned long long>(*p) & ~1ull);
    return (*reinterpret_cast<Vtbl_1412EDCA0**>(p))->f1(p);
}
