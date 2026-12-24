struct Object_140B8BA90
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
extern const char g_000000014169E900[];   // 0x000000014169E900
extern const char g_000000014169E980[];   // 0x000000014169E980
extern const char g_000000014164B0D0[];   // 0x000000014164B0D0
extern const char g_000000014169E9E8[];   // 0x000000014169E9E8
extern const char g_0000000141672B70[];   // 0x0000000141672B70
extern const char g_000000014164FF38[];   // 0x000000014164FF38
extern const char g_0000000141670118[];   // 0x0000000141670118
extern const char g_0000000141672B70_Folded[];   // 0x0000000141672B70
// iblis: differs a second class's base vtable, identical to 0x141672B70 and folded into it by the linker
struct Owner_140B8C1D0
{
    ~Owner_140B8C1D0();   // 0x0000000140B8C1D0
};

// Destroys the members in reverse order: the one at +0x80 through its destructor, the others by resetting each
// member's vtable to its base.
// 0x0000000140B8BA90
void sub_0000000140B8BA90(Object_140B8BA90* pObject)
{
    ((Owner_140B8C1D0*)(pObject->aLast))->~Owner_140B8C1D0();
    pObject->pEighthVtbl = g_000000014169E900;
    pObject->pSeventhVtbl = g_000000014169E980;
    pObject->pSixthVtbl = g_000000014164B0D0;
    pObject->pFifthVtbl = g_000000014169E9E8;
    pObject->pFourthVtbl = g_0000000141672B70;
    pObject->pThirdVtbl = g_000000014164FF38;
    pObject->pSecondVtbl = g_0000000141670118;
    pObject->pFirstVtbl = g_0000000141672B70_Folded;
}
