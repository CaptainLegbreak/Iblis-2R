// Draws a list of meshes into one colour and one depth target.
#include <emmintrin.h>

struct Upload_140890160
{
    void* pBuffer;                          // 0x00
    void* pData;                            // 0x08
    unsigned int nOffset;                   // 0x10
};
struct UploadHeap_140890160
{
    Upload_140890160 Allocate(unsigned int nSize, unsigned int nAlignment);   // 0x0000000140890160
};

struct Clear_140935DD0
{
    float a00[4];
};
// What a pass draws into, how it starts (1: what is there, 2: cleared) and what it keeps.
struct ColorTarget_140935DD0
{
    void* pView;                            // 0x00
    char pad08[8];
    unsigned char nLoad;                    // 0x10
    unsigned char nStore;                   // 0x11
    char pad12[0xE];
    Clear_140935DD0 tClear;                 // 0x20
};
struct DepthTarget_140935DD0
{
    void* pView;                            // 0x00
    char pad08[8];
    unsigned char nLoad;                    // 0x10
    unsigned char nStore;                   // 0x11
    char pad12[0x2E];
};
struct Pass_140935DD0
{
    unsigned int nColors;                   // 0x000
    ColorTarget_140935DD0* pColors;         // 0x008
    DepthTarget_140935DD0* pDepth;          // 0x010
    char pad18[0x18];
    ColorTarget_140935DD0 aColors[8];       // 0x030
    DepthTarget_140935DD0 tDepth;           // 0x1B0

    Pass_140935DD0();   // 0x00000001408E3390
    // iblis: differs the pool constructor of sub_00000001408E3390, seen through this function's view of its items

    __forceinline ColorTarget_140935DD0& AddColor(void* pView)
    {
        ColorTarget_140935DD0& t = aColors[nColors++];
        t.pView = pView;
        return t;
    }
    __forceinline DepthTarget_140935DD0& SetDepth(void* pView)
    {
        if (!pDepth)
            pDepth = &tDepth;
        tDepth.pView = pView;
        return tDepth;
    }
};
// What was thrown away before is written now, and what was kept stays kept.
__forceinline void Keep(unsigned char& nStore)
{
    nStore = nStore != 2 ? 1 : 3;
}
template<class T> __forceinline void LoadDepth(T& t)
{
    t.nLoad = 1;
    t.nStore = t.nStore == 2 ? 3 : 1;
}
template<class T> __forceinline void Load(T& t)
{
    t.nLoad = 1;
    Keep(t.nStore);
}

__forceinline void Clear(ColorTarget_140935DD0& t, const Clear_140935DD0& tClear)
{
    t.nLoad = 2;
    t.tClear = tClear;
    Keep(t.nStore);
}

class Renderer_140935DD0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void BeginPass(const Pass_140935DD0* pPass);   // 0x218
    virtual void EndPass();                 // 0x220
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void SetConstants(int nSlot, void* pBuffer, unsigned int nOffset, unsigned int nSize);   // 0x248
};
struct Device_140935DD0
{
    char pad00[0x20];
    Renderer_140935DD0 tRenderer;           // 0x20
};
struct Context_140816800
{
    void* p00;                              // 0x00
    Device_140935DD0* pDevice;              // 0x08
};
struct Frame_140935DD0
{
    Context_140816800* pContext;            // 0x00
    void* p08;                              // 0x08
    UploadHeap_140890160* pUploads;         // 0x10

    __forceinline Renderer_140935DD0& GetRenderer() const { return pContext->pDevice->tRenderer; }
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Owner_140816800;
struct Batch_1408166D0;
struct Renderer_1408166D0;
void sub_00000001408166D0(Batch_1408166D0* pBatch, Renderer_1408166D0* pRenderer);   // 0x00000001408166D0
void sub_0000000140816800(Owner_140816800* pOwner, Context_140816800* pContext);   // 0x0000000140816800
void sub_0000000140868FE0(void* pContext, void* pView);   // 0x0000000140868FE0
struct Handle_14090DBF0;
struct Scene_14090DBF0;
void sub_000000014090DBF0(Handle_14090DBF0* pHandle, Scene_14090DBF0* pScene, unsigned char nState);   // 0x000000014090DBF0
// iblis: differs the last argument is a number, this caller passes 9, as 14084F600 does

struct Mesh_140935DD0
{
    char a00[0xD0];
};
struct Meshes_140935DD0
{
    const Mesh_140935DD0* pData;            // 0x00
    unsigned long long nSize;               // 0x08

    const Mesh_140935DD0* begin() const { return pData; }
    const Mesh_140935DD0* end() const { return pData + nSize; }
};
void sub_0000000140962900(const Frame_140935DD0* pFrame, const Mesh_140935DD0* pMesh, void* pShader);   // 0x0000000140962900

struct Target_140935DD0
{
    void* p00;                              // 0x00
    void* pView;                            // 0x08
};
struct alignas(8) PassConstants_140935DD0
{
    int n00;                                // 0x00
    int n04;                                // 0x04, the game leaves this and the next two unset
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

inline Owner_140816800* GetOwner() { return reinterpret_cast<Owner_140816800*>(sub_00000001407EA880()); }
struct Slice_140935DD0
{
    unsigned int nOffset;
    void* pBuffer;
};
__forceinline Slice_140935DD0 Write(const Frame_140935DD0& tFrame, const PassConstants_140935DD0& t)
{
    const Upload_140890160 u = tFrame.pUploads->Allocate(sizeof(t), 0x100);
    const Slice_140935DD0 r = { u.nOffset, u.pBuffer };
    *static_cast<PassConstants_140935DD0*>(u.pData) = t;
    return r;
}
__forceinline void SetBuffer(const Frame_140935DD0& tFrame, int nSlot, const Slice_140935DD0& t, unsigned int nSize)
{
    tFrame.GetRenderer().SetConstants(nSlot, t.pBuffer, t.nOffset, nSize);
}
__forceinline void SetPassConstants(const Frame_140935DD0& tFrame, int nMode)
{
    PassConstants_140935DD0 t;
    t.n00 = nMode;
    SetBuffer(tFrame, 30, Write(tFrame, t), sizeof(t));
}
__forceinline void DrawMeshes(const Meshes_140935DD0& tMeshes, const Frame_140935DD0& tFrame, void* pShader)
{
    sub_0000000140816800(GetOwner(), tFrame.pContext);
    const Meshes_140935DD0 t = tMeshes;
    for (const Mesh_140935DD0& tMesh : t)
        sub_0000000140962900(&tFrame, &tMesh, pShader);
}

class DrawPass_140935DD0
{
public:
    virtual void Slot0();
    virtual void* GetShader();
    void sub_0000000140935DD0(void* pUnused, const Meshes_140935DD0& tMeshes, const Frame_140935DD0& tFrame);

    void* pView;                            // 0x08
    Target_140935DD0* pColor;               // 0x10
    void* p18;                              // 0x18
    Target_140935DD0* pDepth;               // 0x20
};
extern const Clear_140935DD0 g_000000014157BA50;   // 0x000000014157BA50

// 0x0000000140935DD0
void DrawPass_140935DD0::sub_0000000140935DD0(void* pUnused, const Meshes_140935DD0& tMeshes, const Frame_140935DD0& tFrame)
{
    sub_00000001408166D0(reinterpret_cast<Batch_1408166D0*>(GetOwner()), reinterpret_cast<Renderer_1408166D0*>(tFrame.pContext));
    sub_0000000140816800(GetOwner(), tFrame.pContext);
    sub_000000014090DBF0(reinterpret_cast<Handle_14090DBF0*>(pColor), reinterpret_cast<Scene_14090DBF0*>(const_cast<Frame_140935DD0*>(&tFrame)), 9);
    Pass_140935DD0 tPass;
    Clear(tPass.AddColor(pColor->pView), g_000000014157BA50);
    LoadDepth(tPass.SetDepth(pDepth->pView));
    tFrame.GetRenderer().BeginPass(&tPass);
    SetPassConstants(tFrame, 0);
    sub_0000000140868FE0(tFrame.pContext, pView);
    DrawMeshes(tMeshes, tFrame, GetShader());
    tFrame.GetRenderer().EndPass();
}
