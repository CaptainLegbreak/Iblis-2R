typedef void* (*Callback_1403BC590)(void* pFirst, void* pSecond, void* pContext, void* pThird);

// 0x00000001403BC590
void sub_00000001403BC590(void* pContext, Callback_1403BC590 pfCallback, void* pFirst, void* pSecond, void* pThird, void** ppResult)
{
    if (*ppResult == nullptr)
    {
        void* pResult = pfCallback(pFirst, pSecond, pContext, pThird);
        if (pResult)
            *ppResult = pResult;
    }
}
