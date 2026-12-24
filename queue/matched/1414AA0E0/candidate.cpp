struct Object_00000001414AA0E0;
typedef void (*Method_00000001414AA0E0)(Object_00000001414AA0E0* pSelf, void* pArg, float fValue);

struct Object_00000001414AA0E0
{
    Method_00000001414AA0E0* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414AA0E0
void sub_00000001414AA0E0(Object_00000001414AA0E0* pSelf, void* pArg, float fValue)
{
    Method_00000001414AA0E0 pMethod = pSelf->pVtable[6];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pArg, fValue);
}
