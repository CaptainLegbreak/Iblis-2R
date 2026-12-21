struct Object_0000000141538770;
typedef void (*Method_0000000141538770)(Object_0000000141538770* pSelf, void* pArg1, int nArg2);

struct Object_0000000141538770
{
    Method_0000000141538770* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// Calls virtual slot 3 through the Control Flow Guard check.
// 0x0000000141538770
void sub_0000000141538770(Object_0000000141538770* pSelf, void* pArg1, int nArg2)
{
    Method_0000000141538770 pMethod = pSelf->pVtable[3];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pArg1, nArg2);
}
