// Records a bottom-level acceleration structure build: a geometry description for each of the engine's records (in
// storage from the allocator), the build flags mapped, then the build on the command list.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Resource_0000000140A20610
{
    char pad00[0x10];
    unsigned long long nGpuAddress;     // 0x10
};

struct Binding_0000000140A20610
{
    unsigned char nKind;                // 0x00  0 texture, 1 buffer
    unsigned int nFlags;                // 0x04
    Resource_0000000140A20610* pMain;   // 0x08
    unsigned int nMainOffset;           // 0x10
    unsigned int nSize;                 // 0x14
    unsigned int nStride;               // 0x18
    unsigned char nLayout;              // 0x1C
    Resource_0000000140A20610* pAux;    // 0x20
    unsigned int nAuxOffset;            // 0x28
    unsigned int nMips;                 // 0x2C
    bool bCompressed;                   // 0x30
    Resource_0000000140A20610* pExtra;  // 0x38
    unsigned int nExtraOffset;          // 0x40
};

struct BufferDesc_0000000140A20610
{
    unsigned int nKind;                 // 0x00
    unsigned int nFlags;                // 0x04
    unsigned long long nSize;           // 0x08
    unsigned long long nAddress;        // 0x10
    unsigned long long nStride;         // 0x18
};

struct TextureDesc_0000000140A20610
{
    unsigned int nKind;                 // 0x00
    unsigned int nFlags;                // 0x04
    unsigned long long nExtraAddress;   // 0x08
    unsigned int nFormat;               // 0x10
    unsigned int nLayout;               // 0x14
    unsigned int nMips;                 // 0x18
    unsigned int nSize;                 // 0x1C
    unsigned long long nAuxAddress;     // 0x20
    unsigned long long nMainAddress;    // 0x28
    unsigned long long nStride;         // 0x30
};

union Desc_0000000140A20610
{
    BufferDesc_0000000140A20610 tBuffer;
    TextureDesc_0000000140A20610 tTexture;
};

void sub_0000000140A20610(Desc_0000000140A20610* pDesc, const Binding_0000000140A20610* pBinding);   // 0x0000000140A20610

// D3D12 D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC (d3d12.h), spelled out with the fields used here
struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_A35020
{
    unsigned int Type;                              // 0x00
    unsigned int Flags;                             // 0x04
    unsigned int NumDescs;                          // 0x08
    unsigned int DescsLayout;                       // 0x0C
    union
    {
        unsigned long long InstanceDescs;           // 0x10
        const Desc_0000000140A20610* pGeometryDescs;
    };
};
struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A35020
{
    unsigned long long DestAccelerationStructureData;                   // 0x00
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_A35020 Inputs; // 0x08
    unsigned long long SourceAccelerationStructureData;                 // 0x20
    unsigned long long ScratchAccelerationStructureData;                // 0x28
};

struct ID3D12GraphicsCommandList4_A35020
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67();
    virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71();
    virtual void BuildRaytracingAccelerationStructure(const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A35020* pDesc,
                                                      unsigned int NumPostbuildInfoDescs, const void* pPostbuildInfoDescs);   // 0x240
};

struct Buffer_A35020
{
    char pad0[0x10];
    unsigned long long nGpuAddress;                 // 0x10
};

// The engine's own build request
struct BuildDesc_A35020
{
    unsigned int nFlags;                            // 0x00 (1 update allowed, 2 fast trace, 4 fast build, 8 compaction)
    unsigned int nGeometries;                       // 0x04
    const Binding_0000000140A20610* pGeometries;    // 0x08
    char pad10[0x18 - 0x10];
    Buffer_A35020* pDest;                           // 0x18
    unsigned int nDestOffset;                       // 0x20
    char pad24[0x28 - 0x24];
    Buffer_A35020* pSource;                         // 0x28
    unsigned int nSourceOffset;                     // 0x30
    char pad34[0x38 - 0x34];
    Buffer_A35020* pScratch;                        // 0x38
    unsigned int nScratchOffset;                    // 0x40
};

struct CommandList_A35020
{
    char pad00[0x40];
    void* pPendingBarriers;                         // 0x40
    char pad48[0x80 - 0x48];
    ID3D12GraphicsCommandList4_A35020* pList;       // 0x80

    void sub_0000000140A38BA0();   // 0x0000000140A38BA0
    void sub_0000000140A35020(const BuildDesc_A35020* pBuild);
};

// 0x0000000140A35020
void CommandList_A35020::sub_0000000140A35020(const BuildDesc_A35020* pBuild)
{
    Buffer_A35020* pDest = pBuild->pDest;
    Buffer_A35020* pSource = pBuild->pSource;
    Buffer_A35020* pScratch = pBuild->pScratch;
    const unsigned int nGeometries = pBuild->nGeometries;

    unsigned int nFlags = pBuild->nFlags & 1;
    if (pBuild->nFlags & 2)
        nFlags |= 4;
    if (pBuild->nFlags & 4)
        nFlags |= 8;
    if (pBuild->nFlags & 8)
        nFlags |= 2;
    if (pSource)
        nFlags |= 0x20;

    Desc_0000000140A20610* pDescs = static_cast<Desc_0000000140A20610*>(sub_0000000140BB4BD0()->Allocate(nGeometries * sizeof(Desc_0000000140A20610), 16));
    for (Desc_0000000140A20610* p = pDescs, *pEnd = pDescs + nGeometries; p != pEnd; ++p)
        new (p) Desc_0000000140A20610();
    for (unsigned int i = 0; i < pBuild->nGeometries; ++i)
        sub_0000000140A20610(&pDescs[i], &pBuild->pGeometries[i]);

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A35020 tDesc;
    tDesc.DestAccelerationStructureData = pDest->nGpuAddress + pBuild->nDestOffset;
    tDesc.Inputs.Type = 1;
    tDesc.Inputs.Flags = nFlags;
    tDesc.Inputs.NumDescs = nGeometries;
    tDesc.Inputs.DescsLayout = 0;
    tDesc.Inputs.pGeometryDescs = pDescs;
    tDesc.SourceAccelerationStructureData = pSource ? pSource->nGpuAddress + pBuild->nSourceOffset : 0;
    tDesc.ScratchAccelerationStructureData = pScratch->nGpuAddress + pBuild->nScratchOffset;

    if (pPendingBarriers)
        sub_0000000140A38BA0();
    pList->BuildRaytracingAccelerationStructure(&tDesc, 0, nullptr);
    sub_0000000140BB4BD0()->Free(pDescs);
}
