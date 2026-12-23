extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Interface_141D0B640;

struct Interface_141D0B640_VTable
{
    void* unk0x000[0x70 / 8];
    void (*Release070)(Interface_141D0B640* pThis, void* pResource);   // 0x70
};

struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
};

extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640
struct Config_1409A0670;
extern Config_1409A0670* g_00000001419ADDE0;   // 0x00000001419ADDE0

struct Frame_1408C0370
{
    char unk0x00[0x08];
    void* pResourceA;                       // 0x08
    void* pResourceB;                       // 0x10
    void* pResourceC;                       // 0x18
    char unk0x20[0x58 - 0x20];
    int bPending;                           // 0x58
};

struct Context_1408C0370
{
    char unk0x00[0x70];
    Frame_1408C0370* apFrames[3];           // 0x70
    volatile char bLocked;                  // 0x88
    char unk0x89[3];
    unsigned int nFrame;                    // 0x8C
};

// Releases the current frame's three resources through the device when the frame is pending, marks it, then
// unlocks the context.
// 0x00000001408C0370
void sub_00000001408C0370()
{
    Context_1408C0370* pContext = (Context_1408C0370*)((void*)g_00000001419ADDE0);
    Frame_1408C0370* pFrame = pContext->apFrames[pContext->nFrame];
    if (pFrame->bPending)
    {
        g_0000000141D0B640->vtbl->Release070(g_0000000141D0B640, pFrame->pResourceA);
        g_0000000141D0B640->vtbl->Release070(g_0000000141D0B640, pFrame->pResourceB);
        g_0000000141D0B640->vtbl->Release070(g_0000000141D0B640, pFrame->pResourceC);
    }
    pFrame->bPending = 1;
    _InterlockedExchange8(&pContext->bLocked, 0);
}
