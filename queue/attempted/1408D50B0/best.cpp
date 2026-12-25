inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_1408B8DC0;
Object_1408B8DC0* sub_00000001408B8DC0(Object_1408B8DC0* pObject);   // 0x00000001408B8DC0
struct Owner_1408D26A0;
void sub_00000001408D26A0(Owner_1408D26A0* pOwner, int nNewCount, unsigned int nOldCount);   // 0x00000001408D26A0
struct Array_1408D9E60;
bool sub_00000001408D9E60(Array_1408D9E60* pArray, unsigned int nNewCount);   // 0x00000001408D9E60

// Where the indices of a batch or of one view go.
struct Indices_1408D50B0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    int nStride;                            // 0x0C
    bool bLarge;                            // 0x10
    char aUnknown11[7];
    bool bLocal;                            // 0x18

    __forceinline void Clear()
    {
        pData = nullptr;
        nCount = 0;
        bLarge = false;
        nStride = -1;
        bLocal = false;
    }
    __forceinline bool IsEmpty() const { return !pData || !nCount; }
};
struct Slot_1408D50B0
{
    void* pData;
    unsigned int nCount;

    Slot_1408D50B0() : pData(nullptr), nCount(0) {}
};
struct Stream_1408D50B0
{
    void* pData;
    unsigned int nCount;
    unsigned int nStride;

    Stream_1408D50B0() : pData(nullptr), nCount(0), nStride(0) {}
};
struct FieldJob_1408D50B0
{
    Stream_1408D50B0 tFields;                // 0x00
    bool bActive;                           // 0x10

    FieldJob_1408D50B0() : bActive(true) {}
};
struct TexcoordJob_1408D50B0
{
    Stream_1408D50B0 tFirst;                 // 0x00
    bool bActive;                           // 0x10
    Stream_1408D50B0 tSecond;                // 0x18
    Slot_1408D50B0 tAtlas;                   // 0x28

    TexcoordJob_1408D50B0() : bActive(false) {}
};
// The vertices to write.
struct GeometryJob_1408D50B0
{
    char aUnknown00[1];

    GeometryJob_1408D50B0() { sub_00000001408B8DC0(reinterpret_cast<Object_1408B8DC0*>(this)); }
};
struct ViewNeed_1408D50B0
{
    unsigned int nFlags;
    unsigned int nView;
    __forceinline const unsigned int& GetView() const { return nView; }
};
struct Needs_1408D50B0
{
    char aUnknown00[0x18];
    const ViewNeed_1408D50B0* pViews;        // 0x18
    unsigned int nViews;                    // 0x20

    __forceinline const ViewNeed_1408D50B0& operator[](unsigned int i) const { return pViews[i]; }
    __forceinline const ViewNeed_1408D50B0& Get(unsigned int i) const { return pViews[i]; }
    __forceinline const ViewNeed_1408D50B0& GetB(unsigned int i) const { return *(const ViewNeed_1408D50B0*)((const char*)pViews + i * sizeof(ViewNeed_1408D50B0)); }
    __forceinline const ViewNeed_1408D50B0& GetC(unsigned int i) const { return *(const ViewNeed_1408D50B0*)((const char*)pViews + (unsigned long long)i * 8); }
    __forceinline const ViewNeed_1408D50B0& GetD(unsigned int i) const { return i[pViews]; }
    __forceinline unsigned int GetE(unsigned int i) const { return ((const unsigned int*)pViews)[i * 2 + 1]; }
    __forceinline unsigned int GetF(unsigned int i) const { return *(&pViews->nView + (unsigned long long)i * 2); }
    __forceinline unsigned int GetG(unsigned int i) const { return *(const unsigned int*)((const char*)&pViews->nView + (unsigned long long)i * 8); }
};
// The buffers of one view.
struct View_1408D50B0
{
    unsigned int nView;                     // 0x000
    char aUnknown004[0x14];
    Indices_1408D50B0 tIndices;              // 0x018
    char aUnknown038[0x1D8];
};
struct Views_1408D50B0
{
    View_1408D50B0* pData;
    unsigned int nCount;
    unsigned int nCapacity;
};
bool sub_00000001409583B0(void* pSetup, void* pUnused, void* pUnused2, Views_1408D50B0* pViews, const Needs_1408D50B0* pNeeds);   // 0x00000001409583B0

struct Batch_1408D50B0
{
    char aUnknown000[8];
    char aSetup[0x499];                     // 0x008
    bool bGpu;                              // 0x4A1
    char aUnknown1E2[6];
    Needs_1408D50B0 tNeeds;                  // 0x4A8
    char aUnknown210[0x140];
    char aRibboner[0x128];                  // 0x610
    Views_1408D50B0 tViews;                  // 0x738
    int nSortMode;                          // 0x748
    char aUnknown48C[0xC];
    Indices_1408D50B0 tIndices;              // 0x758
    char aUnknown4B8[0x140];
    char aGeometry[0x98];                   // 0x8B8
    char aTexcoords[0x38];                  // 0x950
    char aExtra[0x10];                      // 0x988
    char aFields[0x18];                     // 0x998
    bool bLocal;                            // 0x9B0
    void* pRibboner;                        // 0x9B8
    unsigned int nMode;                     // 0x9C0

    __forceinline bool HasStreams() const { return nMode > 0 && !bGpu; }
    __forceinline bool HasRibbons() const { return (int)nMode == 0; }

    bool Allocate();
};

// Clears what the last frame left, makes an entry for each view that wants the batch, and gets the buffers. A batch drawn as
// streams has none here.
// 0x00000001408D50B0
bool Batch_1408D50B0::Allocate()
{
    if (HasStreams())
        return true;
    if (HasRibbons())
    {
        new (aFields) FieldJob_1408D50B0;
        new (aTexcoords) TexcoordJob_1408D50B0;
        new (aExtra) Stream_1408D50B0;
        nSortMode = -1;
        tIndices.Clear();
        new (aGeometry) GeometryJob_1408D50B0;
        Views_1408D50B0& tMine = tViews;
        sub_00000001408D26A0(reinterpret_cast<Owner_1408D26A0*>(tMine.pData), 0, tMine.nCount);
        tMine.nCount = 0;
        bLocal = false;
        pRibboner = aRibboner;
        const unsigned int nViews = tNeeds.nViews;
        if (!sub_00000001408D9E60(reinterpret_cast<Array_1408D9E60*>(&tMine), nViews))
            return false;
        const Needs_1408D50B0& tMyNeeds = tNeeds;
        for (unsigned int i = 0; i < nViews; ++i)
            tMine.pData[i].nView = tMyNeeds.pViews[i].nView;
        // The callee doesn't read its second and third arguments, and what the original passed isn't known.
        if (!sub_00000001409583B0(aSetup, nullptr, nullptr, &tMine, &tMyNeeds))
            return false;
        if (bLocal)
        {
            if (!tIndices.IsEmpty())
                tIndices.bLocal = true;
            for (View_1408D50B0 *pView = tMine.pData, *pEnd = pView + tMine.nCount; pView != pEnd; ++pView)
            {
                if (!pView->tIndices.IsEmpty())
                    pView->tIndices.bLocal = true;
            }
        }
        return true;
    }
    return false;
}
