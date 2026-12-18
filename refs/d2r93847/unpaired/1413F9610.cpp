// When the flag at +0x50CAE0 is set, clears it atomically and runs 0x14122B190 on the member at +0x50CAC8.

extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct sub_00000001413F9610_Object
{
    char _unk0x000000[0x50CAC8];
    char tMember;                                    // +0x50CAC8
    char _unk0x50CAC9[0x17];
    volatile char bPending;                          // +0x50CAE0
};

void sub_000000014122B190(void* pMember);   // 0x000000014122B190

// 0x00000001413F9610
void sub_00000001413F9610(sub_00000001413F9610_Object* pObject)
{
    if (pObject->bPending)
    {
        _InterlockedExchange8(&pObject->bPending, 0);
        sub_000000014122B190(&pObject->tMember);
    }
}
