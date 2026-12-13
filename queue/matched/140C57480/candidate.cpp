extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

void sub_0000000140C47900(void* pObject);   // 0x0000000140C47900

struct sub_0000000140C57480_Holder
{
    char* pObject;              // +0x00
    char unk0x08[0x340];        // +0x08
    volatile char bDone;        // +0x348
};

// 0x0000000140C57480
void sub_0000000140C57480(sub_0000000140C57480_Holder* pHolder)
{
    if (pHolder->pObject)
    {
        sub_0000000140C47900(pHolder->pObject + 0xF0);
        _InterlockedExchange8(&pHolder->bDone, 1);
    }
}
