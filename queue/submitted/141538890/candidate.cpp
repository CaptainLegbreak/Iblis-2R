struct Object_0000000141538890;
typedef void (*Method_0000000141538890)(Object_0000000141538890* pSelf, void* pFirst, void* pSecond);

struct Object_0000000141538890
{
    Method_0000000141538890* pVtable;
};

typedef void (*GuardCheck_00000001415DD258)(void* pTarget);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141538890
void sub_0000000141538890(Object_0000000141538890* pSelf, void* pFirst, void* pSecond)
{
    Method_0000000141538890 pMethod = pSelf->pVtable[0];
    g_00000001415DD258((void*)pMethod);
    pMethod(pSelf, pFirst, pSecond);
}
