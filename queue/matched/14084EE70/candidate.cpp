extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Interface_141C1C470;

struct Interface_141C1C470_VTable
{
    void* unk0x000[0x70 / 8];
    void (*Release070)(Interface_141C1C470* pThis, void* pResource);   // 0x70
};

struct Interface_141C1C470
{
    Interface_141C1C470_VTable* vtbl;       // 0x00
};

extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470
struct Config_14092DA30;
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870

struct Frame_14084EE70
{
    char unk0x00[0x08];
    void* pResourceA;                       // 0x08
    void* pResourceB;                       // 0x10
    void* pResourceC;                       // 0x18
    char unk0x20[0x58 - 0x20];
    int bPending;                           // 0x58
};

struct Context_14084EE70
{
    char unk0x00[0x70];
    Frame_14084EE70* apFrames[3];           // 0x70
    volatile char bLocked;                  // 0x88
    char unk0x89[3];
    unsigned int nFrame;                    // 0x8C
};

// Releases the current frame's three resources through the device when the frame is pending, marks it, then
// unlocks the context.
// 0x000000014084EE70
void sub_000000014084EE70()
{
    Context_14084EE70* pContext = (Context_14084EE70*)((void*)g_00000001418BE870);
    Frame_14084EE70* pFrame = pContext->apFrames[pContext->nFrame];
    if (pFrame->bPending)
    {
        g_0000000141C1C470->vtbl->Release070(g_0000000141C1C470, pFrame->pResourceA);
        g_0000000141C1C470->vtbl->Release070(g_0000000141C1C470, pFrame->pResourceB);
        g_0000000141C1C470->vtbl->Release070(g_0000000141C1C470, pFrame->pResourceC);
    }
    pFrame->bPending = 1;
    _InterlockedExchange8(&pContext->bLocked, 0);
}
