struct Object_00000001414AA250;
typedef void (*Method_00000001414AA250)(Object_00000001414AA250* pSelf, void* pFirst, void* pSecond);

struct Object_00000001414AA250
{
    Method_00000001414AA250* pVtable;
};

typedef void (*GuardCheck_000000014154F220)(void* pTarget);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414AA250
void sub_00000001414AA250(Object_00000001414AA250* pSelf, void* pFirst, void* pSecond)
{
    Method_00000001414AA250 pMethod = pSelf->pVtable[0];
    g_000000014154F220((void*)pMethod);
    pMethod(pSelf, pFirst, pSecond);
}
