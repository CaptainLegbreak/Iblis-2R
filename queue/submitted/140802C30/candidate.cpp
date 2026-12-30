struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0

    char a[0xB0];
};
struct Frame_1408E5B00;
void sub_00000001408E5B00(Frame_1408E5B00* pFrame);   // 0x00000001408E5B00
struct Array_14092A140;
void sub_000000014092A140(Array_14092A140* pArray, void* pList);   // 0x000000014092A140

struct Settings_140802C30
{
    char a00[0x348];
    char tBlock[1];                        // 0x348
};
struct Renderer_140802C30
{
    char a00[0x2DA0];
    Settings_140802C30* pSettings;              // 0x2DA0
};

// Lets go of every render target the renderer keeps, and of its two frames.
// 0x0000000140802C30
void sub_0000000140802C30(Renderer_140802C30* pRenderer)
{
    char* const pBase = reinterpret_cast<char*>(pRenderer);
    sub_00000001408E5B00(reinterpret_cast<Frame_1408E5B00*>(pBase + 0xFFC8));
    sub_00000001408E5B00(reinterpret_cast<Frame_1408E5B00*>(pBase + 0x11010));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFE60)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFF10)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFDB0)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFD00)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFAF0)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    sub_000000014092A140(reinterpret_cast<Array_14092A140*>(pBase + 0x1263F8), pRenderer->pSettings->tBlock);
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFBA0)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFC50)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    Target_14090D9E0* pTargets = reinterpret_cast<Target_14090D9E0*>(pBase + 0xF780);
    for (Target_14090D9E0 *p = pTargets, *pEnd = pTargets + 3; p != pEnd; ++p)
        p->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xFA40)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xF990)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    for (int i = 0; i < 2; ++i)
        reinterpret_cast<Target_14090D9E0*>(pBase + 0xF360)[i].sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xF620)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xF6D0)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xF4C0)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
    reinterpret_cast<Target_14090D9E0*>(pBase + 0xF570)->sub_000000014090D9E0(reinterpret_cast<Owner_14090DE10*>(pRenderer->pSettings->tBlock));
}
