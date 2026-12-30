struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, unsigned char bVisible);   // 0x000000014090DBF0
// iblis: differs this caller passes 9, a set of usage bits; the definition was matched as a bool

struct Block_140890160
{
    void* hBuffer;                          // 0x00
    unsigned char* pData;                   // 0x08
    unsigned int nOffset;                   // 0x10
    unsigned int nSize;                     // 0x14
};
struct UploadBuffer_140890160
{
    Block_140890160 Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140890160
};

struct Color_140854CF0 { float a[4]; };
// White, which targets are cleared to.
static const Color_140854CF0 g_0000000141579E68 = { 1.0f, 1.0f, 1.0f, 1.0f };   // 0x0000000141579E68

// A target the pass writes, with how it is loaded and stored.
struct Target_140854CF0
{
    void* pTexture;                         // 0x00
    char unk08[8];
    unsigned char nLoad;                    // 0x10
    unsigned char nStore;                   // 0x11
    char unk12[0x20 - 0x12];
    Color_140854CF0 tClear;                 // 0x20
};
struct Pass_140854CF0
{
    unsigned int nTargets;                  // 0x00
    char unk04[0x30 - 4];
    Target_140854CF0 aTargets[1];           // 0x30

    void Add(void* pTexture, unsigned char nLoad, Color_140854CF0 tClear)
    {
        Target_140854CF0* const p = &aTargets[nTargets++];
        p->pTexture = pTexture;
        p->nLoad = nLoad;
        Color_140854CF0* const pClear = &p->tClear;
        *pClear = tClear;
        unsigned char* const pStore = &p->nStore;
        *pStore = *pStore != 2 ? 1 : 3;
    }
};

struct Commands_140854CF0
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1A();
    virtual void V1B();
    virtual void V1C();
    virtual void V1D();
    virtual void V1E();
    virtual void V1F();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2A();
    virtual void V2B();
    virtual void V2C();
    virtual void V2D();
    virtual void V2E();
    virtual void V2F();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V3A();
    virtual void V3B();
    virtual void V3C();
    virtual void V3D();
    virtual void V3E();
    virtual void V3F();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void SetConstants(int nSlot, void* hBuffer, unsigned int nOffset, unsigned int nSize);   // 0x248
};
struct Device_140854CF0
{
    char unk0x00[0x20];
    Commands_140854CF0 tCommands;           // 0x20
};
struct Host_140854CF0
{
    char unk0x00[0x08];
    Device_140854CF0* pDevice;              // 0x08
};
struct ScreenData_140854CF0
{
    float fWidth;                           // 0x00
    float fHeight;                          // 0x04
    float fScale;                           // 0x08
    float fUnused;                          // 0x0C
};
struct Frame_140854CF0
{
    Host_140854CF0* pHost;                  // 0x00
    void* p08;                              // 0x08
    UploadBuffer_140890160* pUpload;        // 0x10
};
struct Size_140854CF0 { float x, y; Size_140854CF0(float a, float b) : x(a), y(b) { } };
struct Renderer_140854CF0
{
    char unk0x00[0xEEB8];
    unsigned int nWidth;                    // 0xEEB8
    unsigned int nHeight;                   // 0xEEBC
    char unk0xEEC0[0xFE60 - 0xEEC0];
    void* tOutput;                          // 0xFE60
    void* pOutputView;                      // 0xFE68
    Size_140854CF0 GetSize() const { return Size_140854CF0((float)nWidth, (float)nHeight); }
};
struct Stage_140854CF0
{
    void* pVtbl;                            // 0x00
    Renderer_140854CF0* pRenderer;          // 0x08

    void Begin(Frame_140854CF0* pFrame, Pass_140854CF0* pPass);
};

// Makes the renderer's output the pass's next target and sets the constants with the size of the screen.
// 0x0000000140854CF0
void Stage_140854CF0::Begin(Frame_140854CF0* pFrame, Pass_140854CF0* pPass)
{
    sub_000000014090DBF0((Handle_14090DBF0*)&pRenderer->tOutput, (Scene_14090DBF0*)pFrame, 9);
    pPass->Add(pRenderer->pOutputView, 2, g_0000000141579E68);
    const Block_140890160 tBlock = pFrame->pUpload->Allocate(sizeof(ScreenData_140854CF0), 0x100);
    const unsigned int nOffset = tBlock.nOffset;
    void* const hBuffer = tBlock.hBuffer;
    const Size_140854CF0 tSize = pRenderer->GetSize();
    ScreenData_140854CF0* const pData = (ScreenData_140854CF0*)tBlock.pData;
    pData->fWidth = tSize.x;
    pData->fHeight = tSize.y;
    pData->fScale = 2.11111116f;
    pFrame->pHost->pDevice->tCommands.SetConstants(0x15, hBuffer, nOffset, sizeof(ScreenData_140854CF0));
}
