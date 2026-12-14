struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

struct sub_0000000140DB38F0_Object;

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

typedef void (*Callback_140D9DD70)(void* pArg);

struct Object_140D9DD70
{
    char _unk00[0x38];
    Object_140D9DD70* pSelf;            // 0x38
    char _unk40[0xa8];
    Callback_140D9DD70 pfnCallback;     // 0xE8
};

int sub_0000000140D9F740(Object_140D9DD70* pThis, bool bFlag);   // 0x0000000140D9F740
int sub_0000000140D9EB80(Object_140D9DD70* pThis, void* pFirst, void* pSecond, bool bFlag);   // 0x0000000140D9EB80
int sub_0000000140D9BEA0(Object_140D9DD70* pThis);   // 0x0000000140D9BEA0

// 0x0000000140D9DD70
int sub_0000000140D9DD70(Object_140D9DD70* pThis, bool bNotify, bool bFlag)
{
    int nResult;
    if (sub_0000000140D9F740(pThis, bFlag))
    {
        nResult = sub_0000000140D9EB80(pThis, 0, 0, bFlag);
        if (nResult)
            return nResult;
    }
    nResult = sub_0000000140D9BEA0(pThis);
    if (nResult)
        return nResult;
    Callback_140D9DD70 pfnCallback = pThis->pfnCallback;
    if (pfnCallback)
    {
        pThis->pSelf = pThis;
        pfnCallback(&pThis->pSelf);
    }
    if (bNotify)
        sub_0000000140D81ED0(g_0000000141998658->pSettings, reinterpret_cast<sub_0000000140DB38F0_Object*>(pThis));
    return 0;
}
