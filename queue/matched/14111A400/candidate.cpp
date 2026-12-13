void sub_00000001410EC550(char* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x00000001410EC550

// 0x000000014111A400
void sub_000000014111A400(char* pThis, int* pState, void* pThird, void* pFourth)
{
    if (*pState == 0)
    {
        char* pOwner = *(char**)(pThis + 8);
        sub_00000001410EC550(pOwner + 0x258, pOwner + 0x2A8, pThird, pFourth);
    }
}
