struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

struct sub_0000000140D2F620_Object;

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
void sub_0000000140CFDC00(void* pQueue, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

typedef void (*Callback_140D19AA0)(void* pArg);

struct Object_140D19AA0
{
    char _unk00[0x38];
    Object_140D19AA0* pSelf;            // 0x38
    char _unk40[0xa8];
    Callback_140D19AA0 pfnCallback;     // 0xE8
};

int sub_0000000140D1B470(Object_140D19AA0* pThis, bool bFlag);   // 0x0000000140D1B470
int sub_0000000140D1A8B0(Object_140D19AA0* pThis, void* pFirst, void* pSecond, bool bFlag);   // 0x0000000140D1A8B0
int sub_0000000140D17BD0(Object_140D19AA0* pThis);   // 0x0000000140D17BD0

// 0x0000000140D19AA0
int sub_0000000140D19AA0(Object_140D19AA0* pThis, bool bNotify, bool bFlag)
{
    int nResult;
    if (sub_0000000140D1B470(pThis, bFlag))
    {
        nResult = sub_0000000140D1A8B0(pThis, 0, 0, bFlag);
        if (nResult)
            return nResult;
    }
    nResult = sub_0000000140D17BD0(pThis);
    if (nResult)
        return nResult;
    Callback_140D19AA0 pfnCallback = pThis->pfnCallback;
    if (pfnCallback)
    {
        pThis->pSelf = pThis;
        pfnCallback(&pThis->pSelf);
    }
    if (bNotify)
        sub_0000000140CFDC00(g_00000001418A95B8->pSettings, reinterpret_cast<sub_0000000140D2F620_Object*>(pThis));
    return 0;
}
