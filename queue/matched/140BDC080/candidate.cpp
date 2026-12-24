extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

void sub_0000000140BCC4D0(void* pObject);   // 0x0000000140BCC4D0

struct sub_0000000140BDC080_Holder
{
    char* pObject;              // +0x00
    char unk0x08[0x340];        // +0x08
    volatile char bDone;        // +0x348
};

// 0x0000000140BDC080
void sub_0000000140BDC080(sub_0000000140BDC080_Holder* pHolder)
{
    if (pHolder->pObject)
    {
        sub_0000000140BCC4D0(pHolder->pObject + 0xF0);
        _InterlockedExchange8(&pHolder->bDone, 1);
    }
}
