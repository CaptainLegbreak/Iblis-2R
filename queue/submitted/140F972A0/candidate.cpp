// 0x0000000140F972A0  lane 2r-djd1
// Destructor body: drops the reference held at +0x58 (destroying and freeing the object on the last one), resets
// the vtable to the base's and destroys the member at +0x18.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F972A0
{
    virtual void Destruct(int nFlags);
    long volatile nRefs;                    // 0x08
};

extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct Object_140F972A0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char aMember18[0x40];                   // 0x18
    Shared_140F972A0* pShared;              // 0x58
};

// 0x0000000140F972A0
void sub_0000000140F972A0(Object_140F972A0* pObject)
{
    Shared_140F972A0* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destruct(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pObject->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pObject->aMember18);
}
