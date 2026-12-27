struct UI
{
    char pad0000[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct View_1405F4630;
struct Interface_141C1C470;
struct Interface_141C1C470_VTable
{
    void* unk0x000[0xE8 / 8];
    void (*Slot0E8)(Interface_141C1C470* pThis, void* pOut, void* pKey, View_1405F4630** ppResult);                     // 0xE8
    void* unk0x0F0[(0x100 - 0xF0) / 8];
    void (*Slot100)(Interface_141C1C470* pThis, View_1405F4630* pObject, void* a3, void* a4, int a5, void* pValue);    // 0x100
};
struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
};
extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470
struct D2GlobalStateStrc;
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880

struct Target_1405F4630
{
    void* pFirst;                           // 0x00
    void* p08;                              // 0x08
    void* pSecond;                          // 0x10
    char pad18[0x48];
    int nWidth;                             // 0x60
    int nHeight;                            // 0x64
    char pad68[0x48];
};
extern Target_1405F4630 g_0000000141D5FD80[];   // 0x0000000141D5FD80
// iblis: differs the same objects under the type names this unit uses
extern bool g_0000000141CFB8C8[];   // 0x0000000141CFB8C8
// iblis: differs the same objects under the type names this unit uses

struct Resource_1405F4630
{
    char pad0000[0xBC];
    int nWidth;                             // 0xBC
    int nHeight;                            // 0xC0
    int nC4;                                // 0xC4
    int nC8;                                // 0xC8
    int nCC;                                // 0xCC
    int nD0;                                // 0xD0
    int nD4;                                // 0xD4
    void* pHandle;                          // 0xD8
    void* pTexture;                         // 0xE0
    View_1405F4630* pView;                  // 0xE8
    void* pF0;                              // 0xF0
    bool bRegistered;                       // 0xF8
};
struct Object_14057C630;
Object_14057C630* sub_000000014057C630();   // 0x000000014057C630
void sub_00000001405F4490(void* pMember);   // 0x00000001405F4490

struct Sprite_1405F4630
{
    Resource_1405F4630* pResource;          // 0x00

    void sub_00000001405F4630(int nIndex);
};

// Points the sprite at a figurine's render target: a new resource takes over the target's size and handles and gets a view
// of its own.
// 0x00000001405F4630
void Sprite_1405F4630::sub_00000001405F4630(int nIndex)
{
    const bool bShown = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (!bShown)
        return;
    sub_00000001405F4490(this);
    Resource_1405F4630* pNew = (Resource_1405F4630*)sub_000000014057C630();
    sub_00000001407EA880();
    const Target_1405F4630& tTarget = g_0000000141D5FD80[nIndex];
    int nWidth = tTarget.nWidth;
    int nHeight = tTarget.nHeight;
    pNew->pHandle = tTarget.pFirst;
    pNew->pTexture = tTarget.pSecond;
    pNew->bRegistered = true;
    pNew->nWidth = nWidth;
    pNew->nHeight = nHeight;
    pNew->nD0 = nWidth;
    pNew->nC4 = 0;
    pNew->nC8 = 0;
    pNew->nCC = 1;
    pNew->nD4 = 0;
    sub_00000001407EA880();
    Interface_141C1C470* pDevice = g_0000000141C1C470;
    g_0000000141CFB8C8[nIndex] = true;
    void* pFound;
    auto pfnCreate = pDevice->vtbl->Slot0E8;
    D2GlobalStateStrc* pState = sub_00000001407EA880();
    pfnCreate(pDevice, &pFound, (char*)pState + 0x260, &pNew->pView);
    if (pNew->pView)
        pDevice->vtbl->Slot100(pDevice, pNew->pView, nullptr, nullptr, 1, &pNew->pTexture);
    pResource = pNew;
}
