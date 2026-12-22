struct Unk140950E60Quat
{
    float x, y, z, w;
};

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Texture_140FEFE90;
struct Renderer_140FEFE90;

// What a sprite draws with: its texture, how it is sampled, and its corners and depth.
struct Sprite_140FEFE90
{
    char pad00[0x70];
    Texture_140FEFE90* pTexture;            // 0x70
    int nFilter;                            // 0x78
    char pad7C[0x8C - 0x7C];
    Unk140950E60Quat tFirst;                // 0x8C
    Unk140950E60Quat tSecond;               // 0x9C
    Unk140950E60Quat tThird;                // 0xAC
    float fDepth;                           // 0xBC
};

void sub_0000000140FF2090(Renderer_140FEFE90* pRenderer, const Unk140950E60Quat* pFirst, float fDepth, const Unk140950E60Quat* pSecond,
    const Unk140950E60Quat* pThird, Texture_140FEFE90** ppTexture, int nMode, float fScale, Matrix_14104E650 tMatrix, int nArg9, int nArg10);   // 0x0000000140FF2090
void sub_0000000140FF2500(Renderer_140FEFE90* pRenderer);   // 0x0000000140FF2500

struct Draw_140FEFE90
{
    char pad00[0x30];
    Renderer_140FEFE90* pRenderer;          // 0x30
    Sprite_140FEFE90* pSprite;              // 0x38

    void Submit();
};

// Draws the sprite with an identity transform when it has a texture; otherwise only flushes the renderer.
// 0x0000000140FEFE90
void Draw_140FEFE90::Submit()
{
    Renderer_140FEFE90* pTarget = pRenderer;
    Sprite_140FEFE90* p = pSprite;
    if (!p || !p->pTexture)
    {
        sub_0000000140FF2500(pTarget);
        return;
    }
    int nMode;
    switch (p->nFilter)
    {
    case 0: nMode = 1; break;
    case 1: nMode = 2; break;
    case 2: nMode = 3; break;
    default: nMode = 0; break;
    }
    sub_0000000140FF2090(pTarget, &p->tFirst, p->fDepth, &p->tSecond, &p->tThird, &p->pTexture, nMode, 1.0f, g_0000000142091C90, 0, 1);
}
