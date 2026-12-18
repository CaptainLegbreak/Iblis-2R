// Binds the object to an owner: takes a reference on the owner (+0x80, atomic), stores the owner (+0x60), the
// argument (+0x68) and the flag (+0x70), then counts one more user (+0x44, atomic) on the block the owner's 0x140B69E20
// result holds at +0x88. Written from the disassembly.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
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

struct sub_0000000140AEDD60_Owner
{
    char _unk0x00[0x80];
    long volatile nReferences;                       // +0x80
};

struct sub_0000000140AEDD60_Object
{
    char _unk0x00[0x60];
    sub_0000000140AEDD60_Owner* pOwner;              // +0x60
    void* pArg;                                      // +0x68
    bool bFlag;                                      // +0x70
};

sub_0000000140AED520_Owner* sub_0000000140B69E20(void* pObject);   // 0x0000000140B69E20

// 0x0000000140AEDD60
void sub_0000000140AEDD60(sub_0000000140AEDD60_Object* pObject, sub_0000000140AEDD60_Owner* pOwner, void* pArg, bool bFlag)
{
    _InterlockedExchangeAdd(&pOwner->nReferences, 1);
    pObject->pOwner = pOwner;
    pObject->pArg = pArg;
    pObject->bFlag = bFlag;
    _InterlockedIncrement(&sub_0000000140B69E20(pOwner)->pShared->nRefCount);
}
