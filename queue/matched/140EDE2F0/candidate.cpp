extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern char g_000000014171B3F0[];   // 0x000000014171B3F0

// 0x0000000140F0A650
void sub_0000000140F0A650(void* pMember);

struct sub_0000000140EDE2F0_Object
{
    void** volatile pVtbl;
    char pad0x08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad0x20[0x10];
    char tMember[8];                        // 0x30
};

// 0x0000000140EDE2F0
void sub_0000000140EDE2F0(sub_0000000140EDE2F0_Object* pThis)
{
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    sub_0000000140F0A650(&pThis->tMember);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_00000001417320E0);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
}
