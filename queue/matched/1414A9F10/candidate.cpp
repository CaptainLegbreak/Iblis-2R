struct Object_00000001414A9F10;
typedef void (*Method_00000001414A9F10)(Object_00000001414A9F10* pSelf, void* pArg1, void* pArg2);

struct Object_00000001414A9F10
{
    Method_00000001414A9F10* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// Calls virtual slot 15 through the Control Flow Guard check.
// 0x00000001414A9F10
void sub_00000001414A9F10(Object_00000001414A9F10* pSelf, void* pArg1, void* pArg2)
{
    Method_00000001414A9F10 pMethod = pSelf->pVtable[15];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pArg1, pArg2);
}
