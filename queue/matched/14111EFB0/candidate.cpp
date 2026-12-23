void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Object14111F010;
void sub_000000014111F010(Object14111F010* pObject);   // 0x000000014111F010

struct sub_000000014111EFB0_Obj
{
    char pad0[0x68];
    const void* pFirstVtbl;   // 0x68
    char aFirst[0x20];   // 0x70
    const void* pSecondVtbl;   // 0x90
    char aSecond[0x10];   // 0x98
};

// Member teardown: the two inlined members at +0x90 and +0x68, then the rest.
// 0x000000014111EFB0
void sub_000000014111EFB0(sub_000000014111EFB0_Obj* pThis)
{
    pThis->pSecondVtbl = g_00000001417CBD98;
    sub_0000000140A7CCF0(pThis->aSecond);
    *(const void* volatile*)&pThis->pSecondVtbl = (char*)g_000000014176C5F0;
    *(const void* volatile*)&pThis->pFirstVtbl = g_00000001417CBF80;
    sub_0000000140A7CCF0(pThis->aFirst);
    pThis->pFirstVtbl = (char*)g_000000014176C5F0;
    sub_000000014111F010((Object14111F010*)pThis);
}
