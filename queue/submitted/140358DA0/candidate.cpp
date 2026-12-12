// Copies an object into new storage the way its copy constructor does: the base class's vtable first, then the
// 0x2838 bytes of data, then the derived class's vtable.
extern "C" void* __cdecl memcpy(void* pDestination, const void* pSource, unsigned long long nSize);

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417323E8[];   // 0x00000001417323E8

struct Object_140358DA0
{
    void** pVtbl;               // 0x00
    char aData[0x2838];         // 0x08
};

// 0x0000000140358DA0
Object_140358DA0* sub_0000000140358DA0(Object_140358DA0* pSource, Object_140358DA0* pTarget)
{
    pTarget->pVtbl = g_0000000141717548;
    memcpy(pTarget->aData, pSource->aData, sizeof(pTarget->aData));
    pTarget->pVtbl = g_00000001417323E8;
    return pTarget;
}
