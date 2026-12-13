struct Object_00000001415387D0;
typedef void (*Method_00000001415387D0)(Object_00000001415387D0* pSelf, void* pArg1, int nArg2);

struct Object_00000001415387D0
{
    Method_00000001415387D0* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// Calls virtual slot 4 through the Control Flow Guard check.
// 0x00000001415387D0
void sub_00000001415387D0(Object_00000001415387D0* pSelf, void* pArg1, int nArg2)
{
    Method_00000001415387D0 pMethod = pSelf->pVtable[4];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pArg1, nArg2);
}
