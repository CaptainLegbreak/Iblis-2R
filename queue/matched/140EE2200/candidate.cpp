struct Shared_140EE2200
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs legacy source spelling; ABI-identical

extern const char g_00000001416C3710[];   // 0x00000001416C3710
void sub_0000000140778900(void* pMember);   // 0x0000000140778900
// iblis: differs legacy source spelling; ABI-identical
void sub_0000000140EE18C0(void* pBase);   // 0x0000000140EE18C0
// iblis: differs legacy source spelling; ABI-identical

struct Object_140EE2200
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0xA8 - 0x08];
    Shared_140EE2200* pShared;              // 0xA8
};

// 0x0000000140EE2200
void sub_0000000140EE2200(Object_140EE2200* pThis)
{
    *(const void* volatile*)&pThis->pVtbl = g_00000001416C3710;
    Shared_140EE2200* pShared = *(Shared_140EE2200* volatile*)&pThis->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    sub_0000000140778900((char*)pThis + 0x70);
    sub_0000000140EE18C0(pThis);
}
