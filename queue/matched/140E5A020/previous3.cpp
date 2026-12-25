extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

// 0x0000000140E86320
void sub_0000000140E86320(void* pMember);

struct sub_0000000140E5A020_Object
{
    void** volatile pVtbl;
    char pad0x08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad0x20[0x10];
    char tMember[8];                        // 0x30
};

// 0x0000000140E5A020
void sub_0000000140E5A020(sub_0000000140E5A020_Object* pThis)
{
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pSecondVtbl = vt_DerivedSecond_140F396C0;
    sub_0000000140E86320(&pThis->tMember);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
}
