extern "C" long _InterlockedIncrement(long volatile* pValue);
#pragma intrinsic(_InterlockedIncrement)

struct sub_0000000140AED520_Shared
{
    char _unk0x00[0x44];
    long nRefCount;                                  // +0x44
};

struct sub_0000000140AED520_Owner
{
    char _unk0x00[0x88];
    sub_0000000140AED520_Shared* pShared;            // +0x88
};

struct sub_0000000140AED520_Self
{
    char _unk0x00[0x60];
    void* pFirst;                                    // +0x60
    void* pSecond;                                   // +0x68
};

sub_0000000140AED520_Owner* sub_0000000140B69E20(void* pObject);   // 0x0000000140B69E20

// 0x0000000140AED520
void sub_0000000140AED520(sub_0000000140AED520_Self* pSelf, void* pFirst, void* pSecond)
{
    pSelf->pFirst = pFirst;
    pSelf->pSecond = pSecond;
    _InterlockedIncrement(&sub_0000000140B69E20(pFirst)->pShared->nRefCount);
}
