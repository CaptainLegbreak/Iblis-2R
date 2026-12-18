// Runs 0x1413C6B70 on the held object's +0xF0 member, then sets the flag at +0x348 atomically. Written from the
// disassembly.

extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct sub_00000001413FB880_Self
{
    unsigned char* pObject;                          // +0x000
    char _unk0x008[0x340];
    volatile char bDone;                             // +0x348
};

void sub_00000001413C6B70(void* pMember);   // 0x00000001413C6B70

// 0x00000001413FB880
void sub_00000001413FB880(sub_00000001413FB880_Self* pSelf)
{
    if (pSelf->pObject)
    {
        sub_00000001413C6B70(pSelf->pObject + 0xF0);
        _InterlockedExchange8(&pSelf->bDone, 1);
    }
}
