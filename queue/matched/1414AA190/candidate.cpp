struct Object_00000001414AA190;
typedef void (*Method_00000001414AA190)(Object_00000001414AA190* pSelf, void* pArg1, int nArg2);

struct Object_00000001414AA190
{
    Method_00000001414AA190* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// Calls virtual slot 4 through the Control Flow Guard check.
// 0x00000001414AA190
void sub_00000001414AA190(Object_00000001414AA190* pSelf, void* pArg1, int nArg2)
{
    Method_00000001414AA190 pMethod = pSelf->pVtable[4];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pArg1, nArg2);
}
