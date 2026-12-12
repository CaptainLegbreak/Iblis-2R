extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
void sub_0000000140916DE0(char* pObject, void* pArg, int* pState);   // 0x0000000140916DE0

// 0x0000000140919370
void sub_0000000140919370(char* pThis, void* pArg, int* pState)
{
    char* pObject = *(char**)(pThis + 8);
    if (*pState == 3)
        sub_0000000140916DE0(pObject, pArg, pState);
    else
        _InterlockedExchange8((char volatile*)(pObject + 0xC8), 4);
}
