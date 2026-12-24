void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Object14109A8E0;
void sub_000000014109A8E0(Object14109A8E0* pObject);   // 0x000000014109A8E0

struct sub_000000014109A880_Obj
{
    char pad0[0x68];
    const void* pFirstVtbl;   // 0x68
    char aFirst[0x20];   // 0x70
    const void* pSecondVtbl;   // 0x90
    char aSecond[0x10];   // 0x98
};

// Member teardown: the two inlined members at +0x90 and +0x68, then the rest.
// 0x000000014109A880
void sub_000000014109A880(sub_000000014109A880_Obj* pThis)
{
    pThis->pSecondVtbl = g_00000001416DE3E8;
    sub_0000000140A02FE0(pThis->aSecond);
    *(const void* volatile*)&pThis->pSecondVtbl = (char*)g_000000014167F0C8;
    *(const void* volatile*)&pThis->pFirstVtbl = g_00000001416DE220;
    sub_0000000140A02FE0(pThis->aFirst);
    pThis->pFirstVtbl = (char*)g_000000014167F0C8;
    sub_000000014109A8E0((Object14109A8E0*)pThis);
}
