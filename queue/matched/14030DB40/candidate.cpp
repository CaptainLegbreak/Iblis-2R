// Copies an object into new storage the way its copy constructor does: the base class's vtable first, then the
// 0x2838 bytes of data, then the derived class's vtable.
extern "C" void* __cdecl memcpy(void* pDestination, const void* pSource, unsigned long long nSize);

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645CB8[];   // 0x0000000141645CB8

struct Object_14030DB40
{
    void** pVtbl;               // 0x00
    char aData[0x2838];         // 0x08
};

// 0x000000014030DB40
Object_14030DB40* sub_000000014030DB40(Object_14030DB40* pSource, Object_14030DB40* pTarget)
{
    pTarget->pVtbl = g_000000014162B7F8;
    memcpy(pTarget->aData, pSource->aData, sizeof(pTarget->aData));
    pTarget->pVtbl = g_0000000141645CB8;
    return pTarget;
}
