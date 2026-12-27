struct Owner_14090DE10;
extern Owner_14090DE10 g_0000000141C1C7A8;   // 0x0000000141C1C7A8
// iblis: differs the same objects under the type names this unit uses

struct Handle_140921DF0
{
    int x = 0;
    int y = 0;
};

struct Target_14090D9E0
{
    void* pItem;                            // 0x00
    char pad08[0xA8];

    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

struct Renderer_140921DF0
{
    char pad000[0x28];
    unsigned long long n28;                 // 0x28
    char pad030[0x38];
    Handle_140921DF0 t68;                   // 0x68
    char pad070[0x10];
    Target_14090D9E0 aShadow[4];            // 0x080
    Target_14090D9E0 t340;                  // 0x340
    Target_14090D9E0 t3F0;                  // 0x3F0
    Target_14090D9E0 t4A0;                  // 0x4A0
    Target_14090D9E0 t550;                  // 0x550
    Target_14090D9E0 t600;                  // 0x600
    Target_14090D9E0 t6B0;                  // 0x6B0
};

// Gives the render targets back, when they have been made.
// 0x0000000140921DF0
void sub_0000000140921DF0(Renderer_140921DF0* pThis)
{
    if (!pThis->t4A0.pItem)
        return;
    for (int i = 0; i < 4; ++i)
        pThis->aShadow[i].sub_000000014090D9E0(&g_0000000141C1C7A8);
    pThis->t340.sub_000000014090D9E0(&g_0000000141C1C7A8);
    pThis->t3F0.sub_000000014090D9E0(&g_0000000141C1C7A8);
    pThis->t4A0.sub_000000014090D9E0(&g_0000000141C1C7A8);
    pThis->t550.sub_000000014090D9E0(&g_0000000141C1C7A8);
    if (pThis->t600.pItem)
    {
        pThis->t600.sub_000000014090D9E0(&g_0000000141C1C7A8);
        pThis->t6B0.sub_000000014090D9E0(&g_0000000141C1C7A8);
    }
    if (pThis->t550.pItem)
        pThis->t550.sub_000000014090D9E0(&g_0000000141C1C7A8);
    pThis->n28 = 0;
    pThis->t68 = Handle_140921DF0();
}
