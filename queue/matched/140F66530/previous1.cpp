struct Shared_140F66530
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

typedef void (*FreeHook_140F66530)(void* pMemory, int nFlags);
extern FreeHook_140F66530 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs legacy source spelling; ABI-identical

extern const char g_00000001417B0D10[];   // 0x00000001417B0D10
void sub_00000001407E9A20(void* pMember);   // 0x00000001407E9A20
// iblis: differs legacy source spelling; ABI-identical
void sub_0000000140F65BF0(void* pBase);   // 0x0000000140F65BF0
// iblis: differs legacy source spelling; ABI-identical

struct Object_140F66530
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xA8 - 0x08];
    Shared_140F66530* pShared;              // 0xA8
};

// 0x0000000140F66530
void sub_0000000140F66530(Object_140F66530* pThis)
{
    *(const void* volatile*)&pThis->pVtbl = g_00000001417B0D10;
    Shared_140F66530* pShared = *(Shared_140F66530* volatile*)&pThis->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    sub_00000001407E9A20((char*)pThis + 0x70);
    sub_0000000140F65BF0(pThis);
}
