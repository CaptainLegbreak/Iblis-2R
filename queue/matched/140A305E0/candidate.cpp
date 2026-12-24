// D3D12 D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC (d3d12.h), spelled out with the fields used here
struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_A305E0
{
    unsigned int Type;                              // 0x00 (D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE)
    unsigned int Flags;                             // 0x04 (D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS)
    unsigned int NumDescs;                          // 0x08
    unsigned int DescsLayout;                       // 0x0C (D3D12_ELEMENTS_LAYOUT)
    union
    {
        unsigned long long InstanceDescs;           // 0x10 (D3D12_GPU_VIRTUAL_ADDRESS)
        const void* pGeometryDescs;
        const void* const* ppGeometryDescs;
    };
};
struct D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A305E0
{
    unsigned long long DestAccelerationStructureData;                   // 0x00
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS_A305E0 Inputs; // 0x08
    unsigned long long SourceAccelerationStructureData;                 // 0x20
    unsigned long long ScratchAccelerationStructureData;                // 0x28
};

// ID3D12GraphicsCommandList4, up to BuildRaytracingAccelerationStructure (slot 72)
struct ID3D12GraphicsCommandList4_A305E0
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
    virtual void BuildRaytracingAccelerationStructure(const D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A305E0* pDesc,
                                                                unsigned int NumPostbuildInfoDescs, const void* pPostbuildInfoDescs);
};

// A buffer: its GPU address, and the managed resource a command list hands to 0x140A1EA30 after using it.
struct Resource_140A2F2A0
{
    int nStatus;                                    // 0x00
    void* pUnderlying;                              // 0x08
};
struct Buffer_A305E0
{
    char pad0[0x10];
    unsigned long long nGpuAddress;                 // 0x10
    char pad18[0x60 - 0x18];
    Resource_140A2F2A0* pManaged;                   // 0x60
};

// The engine's own build request
struct BuildDesc_A305E0
{
    unsigned int nFlags;                            // 0x00 (1 update allowed, 2 fast trace, 4 fast build, 8 compaction)
    unsigned char nLayout;                          // 0x04
    char pad05[0x08 - 0x05];
    Buffer_A305E0* pInstances;                      // 0x08
    unsigned int nInstancesOffset;                  // 0x10
    unsigned int nInstances;                        // 0x14
    char pad18[0x28 - 0x18];
    Buffer_A305E0* pDest;                           // 0x28
    unsigned int nDestOffset;                       // 0x30
    char pad34[0x38 - 0x34];
    Buffer_A305E0* pSource;                         // 0x38
    unsigned int nSourceOffset;                     // 0x40
    char pad44[0x48 - 0x44];
    Buffer_A305E0* pScratch;                        // 0x48
    unsigned int nScratchOffset;                    // 0x50
};

// engine layout -> D3D12_ELEMENTS_LAYOUT
extern const int g_00000001416708D8[];   // 0x00000001416708D8

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

struct CommandList_A305E0
{
    char pad0[0x20];
    void* pPendingBarriers;                         // 0x20
    char pad28[0x38 - 0x28];
    void* pTracker;                                 // 0x38
    char pad40[0x60 - 0x40];
    ID3D12GraphicsCommandList4_A305E0* pList;       // 0x60
};

static inline void Track(CommandList_A305E0* pThis, Buffer_A305E0* pBuffer)
{
    Resource_140A2F2A0* pManaged = pBuffer->pManaged;
    if (pManaged && pManaged->pUnderlying)
        sub_0000000140A1EA30(pThis->pTracker, pManaged);
}

// Records a top-level acceleration structure build.
// 0x0000000140A305E0
void sub_0000000140A305E0(CommandList_A305E0* pThis, const BuildDesc_A305E0* pBuild)
{
    Buffer_A305E0* pSource = pBuild->pSource;
    Buffer_A305E0* pInstances = pBuild->pInstances;
    Buffer_A305E0* pDest = pBuild->pDest;
    Buffer_A305E0* pScratch = pBuild->pScratch;

    unsigned int nFlags = pBuild->nFlags & 1;
    if (pBuild->nFlags & 2)
        nFlags |= 4;
    if (pBuild->nFlags & 4)
        nFlags |= 8;
    if (pBuild->nFlags & 8)
        nFlags |= 2;
    if (pSource)
        nFlags |= 0x20;

    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC_A305E0 tDesc;
    tDesc.DestAccelerationStructureData = pDest->nGpuAddress + pBuild->nDestOffset;
    tDesc.Inputs.Type = 0;
    tDesc.Inputs.Flags = nFlags;
    tDesc.Inputs.NumDescs = pBuild->nInstances;
    tDesc.Inputs.DescsLayout = g_00000001416708D8[pBuild->nLayout];
    tDesc.Inputs.InstanceDescs = pInstances->nGpuAddress + pBuild->nInstancesOffset;
    tDesc.SourceAccelerationStructureData = pSource ? pSource->nGpuAddress + pBuild->nSourceOffset : 0;
    tDesc.ScratchAccelerationStructureData = pScratch->nGpuAddress + pBuild->nScratchOffset;

    if (pThis->pPendingBarriers)
        sub_0000000140A37810(reinterpret_cast<char*>(pThis) - 0x20);
    pThis->pList->BuildRaytracingAccelerationStructure(&tDesc, 0, nullptr);

    if (pSource)
        Track(pThis, pSource);
    Track(pThis, pDest);
    Track(pThis, pScratch);
    Track(pThis, pInstances);
}
