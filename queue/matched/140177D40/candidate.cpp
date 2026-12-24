struct D2EventCallback { void (*pfCallback)(void*, void*, int); void* pUserData; };
struct D2EventDispatcher { char unknown[0x50]; D2EventCallback* pBegin50; D2EventCallback* pEnd58; void* pCapacity60; D2EventCallback* pBegin68; D2EventCallback* pEnd70; };
struct Pool_1401781F0;
void sub_00000001401781F0(Pool_1401781F0* pPool, const unsigned int* pFirst, const unsigned int* pLast);   // 0x00000001401781F0
// 0x0000000140177D40
void sub_0000000140177D40(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast)
{
    if (pDispatcher->pBegin50 != pDispatcher->pEnd58)
    {
        for (const int* pId = pFirst; pId != pLast; ++pId)
        {
            D2EventCallback* pBegin = pDispatcher->pBegin50;
            D2EventCallback* pEnd = pDispatcher->pEnd58;
            int nId = *pId;
            for (D2EventCallback* pCallback = pBegin; pCallback != pEnd; ++pCallback)
                pCallback->pfCallback(pCallback->pUserData, pContext, nId);
        }
    }
    sub_00000001401781F0((Pool_1401781F0*)pDispatcher, (const unsigned int*)pFirst, (const unsigned int*)pLast);
}
