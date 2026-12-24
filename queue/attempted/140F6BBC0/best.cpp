struct Unk1408DF570Quat
{
    float x, y, z, w;
};

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 AlignedMatrix_140FCA380;
extern AlignedMatrix_140FCA380 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

struct Texture_140F6BBC0;
struct Renderer_140F6BBC0;

// What a sprite draws with: its texture, how it is sampled, and its corners and depth.
struct Sprite_140F6BBC0
{
    char pad00[0x70];
    Texture_140F6BBC0* pTexture;            // 0x70
    int nFilter;                            // 0x78
    char pad7C[0x8C - 0x7C];
    Unk1408DF570Quat tFirst;                // 0x8C
    Unk1408DF570Quat tSecond;               // 0x9C
    Unk1408DF570Quat tThird;                // 0xAC
    float fDepth;                           // 0xBC
};

void sub_0000000140F6DDC0(Renderer_140F6BBC0* pRenderer, const Unk1408DF570Quat* pFirst, float fDepth, const Unk1408DF570Quat* pSecond,
    const Unk1408DF570Quat* pThird, Texture_140F6BBC0** ppTexture, int nMode, float fScale, Matrix_140FCA380 tMatrix, int nArg9, int nArg10);   // 0x0000000140F6DDC0
void sub_0000000140F6E230(Renderer_140F6BBC0* pRenderer);   // 0x0000000140F6E230

struct Draw_140F6BBC0
{
    char pad00[0x30];
    Renderer_140F6BBC0* pRenderer;          // 0x30
    Sprite_140F6BBC0* pSprite;              // 0x38

    void Submit();
};

// Draws the sprite with an identity transform when it has a texture; otherwise only flushes the renderer.
// 0x0000000140F6BBC0
void Draw_140F6BBC0::Submit()
{
    Renderer_140F6BBC0* pTarget = pRenderer;
    Sprite_140F6BBC0* p = pSprite;
    if (!p || !p->pTexture)
    {
        sub_0000000140F6E230(pTarget);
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
    sub_0000000140F6DDC0(pTarget, &p->tFirst, p->fDepth, &p->tSecond, &p->tThird, &p->pTexture, nMode, 1.0f, g_0000000141FA2680, 0, 1);
}
