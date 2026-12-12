typedef void* (*Callback_140414A10)(void* pFirst, void* pSecond, void* pContext, void* pThird);

// 0x0000000140414A10
void sub_0000000140414A10(void* pContext, Callback_140414A10 pfCallback, void* pFirst, void* pSecond, void* pThird, void** ppResult)
{
    if (*ppResult == nullptr)
    {
        void* pResult = pfCallback(pFirst, pSecond, pContext, pThird);
        if (pResult)
            *ppResult = pResult;
    }
}
