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

struct Binding_0000000140A20610;
struct GeometryDesc_140A2A7C0
{
    void* aWords[7];

    GeometryDesc_140A2A7C0() : aWords() {}
};
union Desc_0000000140A20610;
void sub_0000000140A20610(Desc_0000000140A20610* pDesc, const Binding_0000000140A20610* pBinding);   // 0x0000000140A20610

struct BlasInput_140A2A7C0
{
    unsigned int nFlags;                    // 0x00
    unsigned int nCount;                    // 0x04
    const char* pGeometries;                // 0x08 (0x48 bytes each)
};
struct Inputs_140A2A7C0
{
    int nType;                              // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned int nCount;                    // 0x08
    int nLayout;                            // 0x0C
    GeometryDesc_140A2A7C0* pDescs;         // 0x10
};
struct PrebuildInfo_140A2A7C0
{
    unsigned long long nResult;             // 0x00
    unsigned long long nScratch;            // 0x08
    unsigned long long nUpdateScratch;      // 0x10
};
struct Device_140A2A7C0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B(); virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B(); virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B(); virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B(); virtual void v3C(); virtual void v3D(); virtual void v3E();
    virtual void GetPrebuildInfo(const Inputs_140A2A7C0* pInputs, PrebuildInfo_140A2A7C0* pInfo);   // +0x1F8
};
struct Sizes_140A2A7C0
{
    unsigned int nResult;                   // 0x00
    unsigned int nScratch;                  // 0x04
    unsigned int nUpdateScratch;            // 0x08
};
struct Context_140A2A7C0
{
    char pad00[0x98];
    Device_140A2A7C0* pDevice;              // 0x98

    Sizes_140A2A7C0 sub_0000000140A2A7C0(const BlasInput_140A2A7C0& tInput);
};

static __forceinline unsigned int ConvertFlags_140A2A7C0(unsigned int nFlags)
{
    unsigned int nResult = nFlags & 1;
    if (nFlags & 2)
        nResult |= 4;
    if (nFlags & 4)
        nResult |= 8;
    if (nFlags & 8)
        nResult |= 2;
    return nResult;
}

// The sizes a bottom-level acceleration structure needs for these geometries.
// 0x0000000140A2A7C0
Sizes_140A2A7C0 Context_140A2A7C0::sub_0000000140A2A7C0(const BlasInput_140A2A7C0& tInput)
{
    unsigned int nFlags = ConvertFlags_140A2A7C0(tInput.nFlags);
    unsigned int nCount = tInput.nCount;
    GeometryDesc_140A2A7C0* pDescs = static_cast<GeometryDesc_140A2A7C0*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(GeometryDesc_140A2A7C0), 16));
    for (GeometryDesc_140A2A7C0* p = pDescs; p != pDescs + nCount; ++p)
        new (p) GeometryDesc_140A2A7C0();
    for (unsigned int i = 0; i < tInput.nCount; i++)
        sub_0000000140A20610(reinterpret_cast<Desc_0000000140A20610*>(&pDescs[i]), reinterpret_cast<const Binding_0000000140A20610*>(tInput.pGeometries + i * 0x48ull));
    Inputs_140A2A7C0 tInputs;
    tInputs.nType = 1;
    tInputs.nFlags = nFlags;
    tInputs.nCount = nCount;
    tInputs.nLayout = 0;
    tInputs.pDescs = pDescs;
    PrebuildInfo_140A2A7C0 tInfo;
    pDevice->GetPrebuildInfo(&tInputs, &tInfo);
    Sizes_140A2A7C0 tSizes;
    tSizes.nResult = (unsigned int)tInfo.nResult;
    tSizes.nScratch = (unsigned int)tInfo.nScratch;
    tSizes.nUpdateScratch = (unsigned int)tInfo.nUpdateScratch;
    sub_0000000140BB4BD0()->Free(pDescs);
    return tSizes;
}
