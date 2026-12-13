struct Object_00000001415386C0;
typedef void (*Method_00000001415386C0)(Object_00000001415386C0* pSelf, void* pArg1, void* pArg2);

struct Object_00000001415386C0
{
    Method_00000001415386C0* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// Calls virtual slot 1 through the Control Flow Guard check.
// 0x00000001415386C0
void sub_00000001415386C0(Object_00000001415386C0* pSelf, void* pArg1, void* pArg2)
{
    Method_00000001415386C0 pMethod = pSelf->pVtable[1];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pArg1, pArg2);
}
