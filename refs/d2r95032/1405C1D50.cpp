// Ported by tools/clone_port.py from the verified 0x00000001401B5690 (sub_00000001401B5690): the same code once relocations are masked.
struct D2EventCallback { void (*pfCallback)(void*, void*, int); void* pUserData; };
struct D2EventDispatcher { char unknown[0x50]; D2EventCallback* pBegin50; D2EventCallback* pEnd58; void* pCapacity60; D2EventCallback* pBegin68; D2EventCallback* pEnd70; };
struct Pool_1401B5B40;
void sub_00000001401B5B40(Pool_1401B5B40* pPool, const unsigned int* pFirst, const unsigned int* pLast);   // 0x00000001401B5B40
// 0x00000001405C1D50
void sub_00000001405C1D50(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast)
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
    sub_00000001401B5B40((Pool_1401B5B40*)pDispatcher, (const unsigned int*)pFirst, (const unsigned int*)pLast);
}
