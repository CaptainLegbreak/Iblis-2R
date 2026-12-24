// Binds the frame's constant buffers and textures for a draw: the scene block to stage 0x13, the three batch
// record sets, the lookup-table entry for a fixed key to stage 0x18, and three textures to stages 0xF, 0x11 and 0x10.
struct Batch_1408166D0;
struct Renderer_1408166D0;
struct Owner_140816770;
struct Context_140816770;
struct Owner_140816800;
struct Context_140816800;
struct Entry_140926450
{
    unsigned int nKey;                  // 0x00
    char pad0x04[0x04];
    void* pData;                        // 0x08
    char pad0x10[0x08];
    unsigned int nCount;                // 0x18
    char pad0x1C[0x04];
};
struct Table_140926450
{
    Entry_140926450* pEntries;          // 0x00
    unsigned long long nEntries;        // 0x08
};

struct IContext_14080F4A0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void SetTexture_240(int nStage, void* pTexture);                                       // 0x240
    virtual void Bind_248(int nStage, void* pData, unsigned int nCount, unsigned int nStride);       // 0x248
};

struct Device_14080F4A0
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x18];
    IContext_14080F4A0 tContext;            // 0x20
};

struct Renderer_14080F4A0
{
    Device_14080F4A0* pUnknown00;           // 0x00
    Device_14080F4A0* pDevice;              // 0x08
};

struct Tables_14080F4A0
{
    char unk0x0000[0x3878];
    Table_140926450 tTable;                 // 0x3878
};

struct DrawContext_14080F4A0
{
    Renderer_14080F4A0* pRenderer;          // 0x00
    char unk0x08[0x18];
    Tables_14080F4A0* pTables;              // 0x20
};

struct Frame_14080F4A0
{
    char unk0x00000[0x6674];
    unsigned int nIndex6674;                // 0x6674
    char unk0x06678[0x6BD4 - 0x6678];
    unsigned int nIndex6BD4;                // 0x6BD4
    char unk0x06BD8[0xF0D0 - 0x6BD8];
    char tBlockF0D0[0xF358 - 0xF0D0];      // 0xF0D0
    void* pSceneData;                       // 0xF358
    char unk0x0F360[0x08];
    unsigned int nSceneCount;               // 0xF368
    char unk0x0F36C[0x15E78 - 0xF36C];
    void* aTextures15E78[3][3];             // 0x15E78
    char unk0x15EC0[0x1CE68 - 0x15EC0];
    void* aTextures1CE68[8];                // 0x1CE68
};

void sub_00000001408166D0(Batch_1408166D0* pBatch, Renderer_1408166D0* pRenderer);   // 0x00000001408166D0
void sub_0000000140816770(Owner_140816770* pOwner, Context_140816770* pContext);     // 0x0000000140816770
void sub_0000000140816800(Owner_140816800* pOwner, Context_140816800* pContext);     // 0x0000000140816800
void sub_0000000140868FE0(Renderer_14080F4A0* pRenderer, void* pBlock);              // 0x0000000140868FE0
Entry_140926450* sub_0000000140926450(const Table_140926450* pTable, const unsigned int* pKey);   // 0x0000000140926450
extern const unsigned int g_0000000141579C3C;   // 0x0000000141579C3C

inline void BindEntry(DrawContext_14080F4A0* pDraw, int nStage, const Entry_140926450* pEntry, unsigned int nStride)
{
    pDraw->pRenderer->pDevice->tContext.Bind_248(nStage, pEntry->pData, pEntry->nCount, nStride);
}

// 0x000000014080F4A0
void sub_000000014080F4A0(Frame_14080F4A0* pFrame, DrawContext_14080F4A0* pDraw, unsigned int nMode)
{
    pDraw->pRenderer->pDevice->tContext.Bind_248(0x13, pFrame->pSceneData, pFrame->nSceneCount, 0xA0);
    sub_00000001408166D0(reinterpret_cast<Batch_1408166D0*>(pFrame), reinterpret_cast<Renderer_1408166D0*>(pDraw->pRenderer));
    sub_0000000140816770(reinterpret_cast<Owner_140816770*>(pFrame), reinterpret_cast<Context_140816770*>(pDraw->pRenderer));
    sub_0000000140816800(reinterpret_cast<Owner_140816800*>(pFrame), reinterpret_cast<Context_140816800*>(pDraw->pRenderer));
    sub_0000000140868FE0(pDraw->pRenderer, pFrame->tBlockF0D0);
    BindEntry(pDraw, 0x18, sub_0000000140926450(&pDraw->pTables->tTable, &g_0000000141579C3C), 0x100);
    pDraw->pRenderer->pDevice->tContext.SetTexture_240(0xF, pFrame->aTextures1CE68[pFrame->nIndex6674]);
    pDraw->pRenderer->pDevice->tContext.SetTexture_240(0x11, pFrame->aTextures15E78[2][pFrame->nIndex6BD4]);
    if (nMode == 2)
        pDraw->pRenderer->pDevice->tContext.SetTexture_240(0x10, pFrame->aTextures15E78[0][pFrame->nIndex6BD4]);
    else
        pDraw->pRenderer->pDevice->tContext.SetTexture_240(0x10, pFrame->aTextures15E78[1][pFrame->nIndex6BD4]);
}
