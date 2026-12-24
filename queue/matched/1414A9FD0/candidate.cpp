struct Object_00000001414A9FD0;
typedef void (*Method_00000001414A9FD0)(Object_00000001414A9FD0* pSelf, void* pArg, float fValue);

struct Object_00000001414A9FD0
{
    Method_00000001414A9FD0* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414A9FD0
void sub_00000001414A9FD0(Object_00000001414A9FD0* pSelf, void* pArg, float fValue)
{
    Method_00000001414A9FD0 pMethod = pSelf->pVtable[5];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pArg, fValue);
}
