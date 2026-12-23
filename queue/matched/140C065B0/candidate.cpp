struct Object_140C065B0
{
    char pad0[0x08];
    const void* pFirstVtbl;   // 0x08
    char pad10[0x18 - 0x10];
    const void* pSecondVtbl;   // 0x18
    char pad20[0x30 - 0x20];
    const void* pThirdVtbl;   // 0x30
    char pad38[0x40 - 0x38];
    const void* pFourthVtbl;   // 0x40
    char pad48[0x50 - 0x48];
    const void* pFifthVtbl;   // 0x50
    const void* pSixthVtbl;   // 0x58
    char pad60[0x68 - 0x60];
    const void* pSeventhVtbl;   // 0x68
    const void* pEighthVtbl;   // 0x70
    char pad78[0x80 - 0x78];
    char aLast[8];   // 0x80
};
extern const char g_000000014178BF00[];   // 0x000000014178BF00
extern const char g_000000014178BE90[];   // 0x000000014178BE90
extern const char g_0000000141737BC8[];   // 0x0000000141737BC8
extern const char g_000000014178BDC8[];   // 0x000000014178BDC8
extern const char g_000000014175FD70[];   // 0x000000014175FD70
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
extern const char g_000000014175FD70_Folded[];   // 0x000000014175FD70
// iblis: differs a second class's base vtable, identical to 0x14175FD70 and folded into it by the linker
struct Owner_140C06D10
{
    ~Owner_140C06D10();   // 0x0000000140C06D10
};

// Destroys the members in reverse order: the one at +0x80 through its destructor, the others by resetting each
// member's vtable to its base.
// 0x0000000140C065B0
void sub_0000000140C065B0(Object_140C065B0* pObject)
{
    ((Owner_140C06D10*)(pObject->aLast))->~Owner_140C06D10();
    pObject->pEighthVtbl = g_000000014178BF00;
    pObject->pSeventhVtbl = g_000000014178BE90;
    pObject->pSixthVtbl = g_0000000141737BC8;
    pObject->pFifthVtbl = g_000000014178BDC8;
    pObject->pFourthVtbl = g_000000014175FD70;
    pObject->pThirdVtbl = g_000000014173CBA8;
    pObject->pSecondVtbl = g_000000014175CFD0;
    pObject->pFirstVtbl = g_000000014175FD70_Folded;
}
