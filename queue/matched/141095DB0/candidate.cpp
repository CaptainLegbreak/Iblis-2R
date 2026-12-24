void Broadcast(char* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x0000000141068270

// 0x0000000141095DB0
void sub_0000000141095DB0(char* pThis, int* pState, void* pThird, void* pFourth)
{
    if (*pState == 0)
    {
        char* pOwner = *(char**)(pThis + 8);
        Broadcast(pOwner + 0x258, pOwner + 0x2A8, pThird, pFourth);
    }
}
