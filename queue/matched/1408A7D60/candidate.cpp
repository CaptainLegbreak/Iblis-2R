extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
void sub_00000001408A57C0(char* pObject, void* pArg, int* pState);   // 0x00000001408A57C0

// 0x00000001408A7D60
void sub_00000001408A7D60(char* pThis, void* pArg, int* pState)
{
    char* pObject = *(char**)(pThis + 8);
    if (*pState == 3)
        sub_00000001408A57C0(pObject, pArg, pState);
    else
        _InterlockedExchange8((char volatile*)(pObject + 0xC8), 4);
}
