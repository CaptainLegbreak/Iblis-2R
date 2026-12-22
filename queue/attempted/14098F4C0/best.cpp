struct Texture_14098F4C0;
struct Bound_14098F4C0
{
    void* p00;
    Texture_14098F4C0* pTexture;            // 0x08
};
struct Target_14098F4C0
{
    Texture_14098F4C0* pTexture;            // 0x00
    char pad0x08[0x20];
};
struct Renderer_14098F4C0
{
    char pad0x000[0x408];
    Bound_14098F4C0* pDepth;                // 0x408
    char pad0x410[8];
    void* pQueries;                         // 0x418
    char pad0x420[0x28];
    Target_14098F4C0* pTargets;             // 0x448
};
struct Desc_14098F4C0
{
    char pad0x000[0x10C];
    unsigned int nPasses;                   // 0x10C
};

// How an attachment's contents are treated at the start and the end of the pass.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline void SetL(void* p) { *(char*)p = 1; }
enum E : unsigned char { A, B, C, D };
static __forceinline unsigned char Combine(unsigned char n) { if (n != 2) return 1; return 3; }
__forceinline int Combine2(int a, int b) { return a == 2 ? 3 : b; }
struct Ops_14098F4C0
{
    unsigned char nLoad;                    // 0x00
    unsigned char nStore;                   // 0x01
    __forceinline void Set(int a, int b) { nLoad = a; nStore = b; }

    __forceinline void SetClear()
    {
        nLoad = 1; int n = nStore; if (n == 2) n = 3; else n = 1; nStore = n;
    }
};
struct Color_14098F4C0
{
    Texture_14098F4C0* pTexture;            // 0x00
    char pad0x08[8];
    Ops_14098F4C0 tOps;                     // 0x10
    char pad0x12[0x1E];
};
struct Depth_14098F4C0
{
    Texture_14098F4C0* pTexture;            // 0x00
    char pad0x08[8];
    Ops_14098F4C0 tDepth;                   // 0x10
    char pad0x12[0x16];
    Ops_14098F4C0 tStencil;                 // 0x28
};
struct PassInfo_14098F4C0
{
    unsigned int nColors;                   // 0x000
    char pad0x004[0x0C];
    Depth_14098F4C0* pDepth;                // 0x010
    char pad0x018[0x18];
    Color_14098F4C0 aColors[8];             // 0x030
    Depth_14098F4C0 tDepth;                 // 0x1B0

    __forceinline Depth_14098F4C0& Depth()
    {
        if (!pDepth)
            pDepth = &tDepth;
        return tDepth;
    }
    __forceinline void AddColor(Texture_14098F4C0* pTexture)
    {
        Color_14098F4C0& t = aColors[nColors++];
        t.pTexture = pTexture;
        t.tOps.SetClear();
    }
    __forceinline void ClearDepth(Texture_14098F4C0* pTexture)
    {
        Depth_14098F4C0& t = Depth();
        t.pTexture = pTexture;
        t.tDepth.SetClear();
    }
    __forceinline void ClearStencil(Texture_14098F4C0* pTexture)
    {
        Depth_14098F4C0& t = Depth();
        t.pTexture = pTexture;
        t.tStencil.SetClear();
    }
};
static_assert(sizeof(Color_14098F4C0) == 0x30, "");

template <int N> struct Slots_14098F4C0 : Slots_14098F4C0<N - 1> { virtual void Slot(char (*)[N]); };
template <> struct Slots_14098F4C0<0> {};
struct Part_14098F4C0 : Slots_14098F4C0<42>
{
    virtual void BeginQuery(void* pQueries, unsigned char a, unsigned char b, unsigned int nIndex);   // slot 42
};
template <int N> struct More_14098F4C0 : More_14098F4C0<N - 1> { virtual void Slot2(char (*)[N]); };
template <> struct More_14098F4C0<0> : Part_14098F4C0 {};
struct Recorder_14098F4C0 : More_14098F4C0<46>
{
    virtual void SetMarker(void* pMarker);  // slot 89
};
struct Device_14098F4C0
{
    char pad0x00[0x20];
    char aRecorder[8];                      // 0x20

    Recorder_14098F4C0* Recorder() { return reinterpret_cast<Recorder_14098F4C0*>(aRecorder); }
};
struct Context_14098F4C0
{
    void* p00;
    Device_14098F4C0* pDevice;              // 0x08
};

struct PassWriter_14098F4C0
{
    void* p00;
    unsigned int nPass;                     // 0x08
    unsigned int nTarget;                   // 0x0C
    Desc_14098F4C0* pDesc;                  // 0x10
    Renderer_14098F4C0* pRenderer;          // 0x18

    bool sub_000000014098F4C0(Context_14098F4C0** ppContext, PassInfo_14098F4C0& tInfo);
};

// Fills in the render pass for the current target: one cleared color attachment and a cleared depth and stencil.
// 0x000000014098F4C0
bool PassWriter_14098F4C0::sub_000000014098F4C0(Context_14098F4C0** ppContext, PassInfo_14098F4C0& tInfo)
{
    if (nPass < pDesc->nPasses)
    {
        Context_14098F4C0* pContext = *ppContext;
        pContext->pDevice->Recorder()->BeginQuery(pRenderer->pQueries, 1, 9, nTarget);
        tInfo.AddColor(pRenderer->pTargets[nTarget].pTexture);
        tInfo.ClearDepth(pRenderer->pDepth->pTexture);
        tInfo.ClearStencil(pRenderer->pDepth->pTexture);
        pContext->pDevice->Recorder()->SetMarker(nullptr);
        return true;
    }
    return false;
}
