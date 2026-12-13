struct Object_0000000141538370;
typedef void (*Method_0000000141538370)(Object_0000000141538370* pSelf, void* pArg1, void* pArg2);

struct Object_0000000141538370
{
    Method_0000000141538370* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// Calls virtual slot 10 through the Control Flow Guard check.
// 0x0000000141538370
void sub_0000000141538370(Object_0000000141538370* pSelf, void* pArg1, void* pArg2)
{
    Method_0000000141538370 pMethod = pSelf->pVtable[10];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pArg1, pArg2);
}
