// Records a top-level acceleration structure build: fills the build description from the request (destination,
// instance list, optional source for an in-place update, scratch; flags mapped from the request's bits) and asks the
// command list (+0x80) to build it, first flushing pending work when there is some (+0x40).
struct Buffer_140A351E0
{
    char pad00[0x10];
    unsigned long long nGpuAddress;         // 0x10
};

struct Request_140A351E0
{
    unsigned int dwFlags;                   // 0x00
    unsigned char nLayout;                  // 0x04
    char pad05[3];
    Buffer_140A351E0* pInstances;           // 0x08
    unsigned int nInstanceOffset;           // 0x10
    unsigned int nInstanceCount;            // 0x14
    char pad18[0x10];
    Buffer_140A351E0* pDest;                // 0x28
    unsigned int nDestOffset;               // 0x30
    char pad34[4];
    Buffer_140A351E0* pSource;              // 0x38
    unsigned int nSourceOffset;             // 0x40
    char pad44[4];
    Buffer_140A351E0* pScratch;             // 0x48
    unsigned int nScratchOffset;            // 0x50
};

struct BuildDesc_140A351E0
{
    unsigned long long nDest;               // 0x00
    unsigned int nType;                     // 0x08
    unsigned int dwFlags;                   // 0x0C
    unsigned int nNumDescs;                 // 0x10
    unsigned int nDescsLayout;              // 0x14
    unsigned long long nInstanceDescs;      // 0x18
    unsigned long long nSource;             // 0x20
    unsigned long long nScratch;            // 0x28
};

struct CommandList_140A351E0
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
    virtual void BuildRaytracingAccelerationStructure(const BuildDesc_140A351E0* pDesc, unsigned int nPostbuildInfoDescs, const void* pPostbuildInfoDescs);
};

extern const int g_00000001416708D8[];   // 0x00000001416708D8

struct Context_140A351E0
{
    char pad00[0x40];
    void* pPending;                         // 0x40
    char pad48[0x38];
    CommandList_140A351E0* pCommandList;    // 0x80
};
void sub_0000000140A38BA0(Context_140A351E0* pContext);   // 0x0000000140A38BA0

// 0x0000000140A351E0
void sub_0000000140A351E0(Context_140A351E0* pContext, Request_140A351E0* pRequest)
{
    unsigned int dwFlags = pRequest->dwFlags & 1;
    if (pRequest->dwFlags & 2)
        dwFlags |= 4;
    if (pRequest->dwFlags & 4)
        dwFlags |= 8;
    if (pRequest->dwFlags & 8)
        dwFlags |= 2;
    if (pRequest->pSource)
        dwFlags |= 0x20;
    BuildDesc_140A351E0 tDesc;
    tDesc.nDest = pRequest->pDest->nGpuAddress + pRequest->nDestOffset;
    tDesc.nType = 0;
    tDesc.dwFlags = dwFlags;
    tDesc.nNumDescs = pRequest->nInstanceCount;
    tDesc.nDescsLayout = g_00000001416708D8[pRequest->nLayout];
    tDesc.nInstanceDescs = pRequest->pInstances->nGpuAddress + pRequest->nInstanceOffset;
    tDesc.nSource = pRequest->pSource ? pRequest->pSource->nGpuAddress + pRequest->nSourceOffset : 0;
    tDesc.nScratch = pRequest->pScratch->nGpuAddress + pRequest->nScratchOffset;
    if (pContext->pPending)
        sub_0000000140A38BA0(pContext);
    pContext->pCommandList->BuildRaytracingAccelerationStructure(&tDesc, 0, nullptr);
}
