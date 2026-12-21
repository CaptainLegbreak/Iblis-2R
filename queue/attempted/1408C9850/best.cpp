struct Entry_1405B70D0;

struct Object_1405A27B0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nHandle;                          // 0x10
    char pad18[0x288 - 0x18];
    bool bFlag;                                 // 0x288
    char pad289[0x290 - 0x289];
};

void sub_00000001405A37A0(Object_1405A27B0* pThis, const Object_1405A27B0* pOther);   // 0x00000001405A37A0
void sub_00000001405B70D0(Entry_1405B70D0* pFirst, Entry_1405B70D0* pLast);   // 0x00000001405B70D0

// 0x00000001408C9850
Object_1405A27B0* sub_00000001408C9850(void* pUnused, Object_1405A27B0* pFirst, Object_1405A27B0* pLast, Object_1405A27B0* pOut)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pOut->pData = &pOut->pad18[0];
        pOut->nCount = 0;
        pOut->nHandle = 0x8000000000000002LL;
        sub_00000001405A37A0(pOut, pFirst);
        pOut->bFlag = pFirst->bFlag;
        ++pOut;
    }
    sub_00000001405B70D0((Entry_1405B70D0*)pOut, (Entry_1405B70D0*)pOut);
    return pOut;
}
