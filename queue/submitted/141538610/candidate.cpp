struct Object_0000000141538610;
typedef void (*Method_0000000141538610)(Object_0000000141538610* pSelf, void* pArg, float fValue);

struct Object_0000000141538610
{
    Method_0000000141538610* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141538610
void sub_0000000141538610(Object_0000000141538610* pSelf, void* pArg, float fValue)
{
    Method_0000000141538610 pMethod = pSelf->pVtable[5];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pArg, fValue);
}
