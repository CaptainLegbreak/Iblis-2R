struct Object_00000001414AA130;
typedef void (*Method_00000001414AA130)(Object_00000001414AA130* pSelf, void* pArg1, int nArg2);

struct Object_00000001414AA130
{
    Method_00000001414AA130* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// Calls virtual slot 3 through the Control Flow Guard check.
// 0x00000001414AA130
void sub_00000001414AA130(Object_00000001414AA130* pSelf, void* pArg1, int nArg2)
{
    Method_00000001414AA130 pMethod = pSelf->pVtable[3];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pArg1, nArg2);
}
