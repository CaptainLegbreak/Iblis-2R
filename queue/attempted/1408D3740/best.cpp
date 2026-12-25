inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Owner_1408D2730;
void sub_00000001408D2730(Owner_1408D2730* pOwner, int nNewCount, unsigned int nOldCount);   // 0x00000001408D2730
struct TripleArray_1408DCAB0;
bool sub_00000001408D9D60(TripleArray_1408DCAB0* pArray, unsigned int nSize);   // 0x00000001408D9D60
struct Object_00000001408B8BF0;
void sub_00000001408B8BF0(Object_00000001408B8BF0* pThis);   // 0x00000001408B8BF0
struct Item_1408D9C90;
void sub_00000001408D27C0(Item_1408D9C90* pItems, int nNewCount, unsigned int nOldCount);   // 0x00000001408D27C0
struct Array_1408D9C90;
bool sub_00000001408D9C90(Array_1408D9C90* pArray, unsigned int nNewCount);   // 0x00000001408D9C90

// Where the indices of a batch or of one view go.
struct Indices_1408D3740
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
struct Slot_1408D3740
{
    void* pData;
    unsigned int nCount;

    Slot_1408D3740() : pData(nullptr), nCount(0) {}
};
struct Stream_1408D3740
{
    void* pData;
    unsigned int nCount;
    unsigned int nStride;

    Stream_1408D3740() : pData(nullptr), nCount(0), nStride(0) {}
};
// What is written for all views of a batch drawn as streams.
struct StreamJob_1408D3740
{
    Slot_1408D3740 aSlots[7];
};
struct FieldJob_1408D3740
{
    Stream_1408D3740 tFields;                // 0x00
    bool bActive;                           // 0x10

    FieldJob_1408D3740() : bActive(true) {}
};
struct TexcoordJob_1408D3740
{
    bool bActive;                           // 0x00
    Stream_1408D3740 tFirst;                 // 0x08
    Stream_1408D3740 tSecond;                // 0x18
    Slot_1408D3740 tAtlas;                   // 0x28

    TexcoordJob_1408D3740() : bActive(false) {}
};
struct ViewNeed_1408D3740
{
    unsigned int nFlags;
    unsigned int nView;
};
struct Needs_1408D3740
{
    char aUnknown00[0x18];
    const ViewNeed_1408D3740* pViews;        // 0x18
    unsigned int nViews;                    // 0x20

};
// The buffers of one view of a batch drawn as streams, and of one drawn as billboards.
struct StreamView_1408D3740
{
    unsigned int nView;                     // 0x000
    char aUnknown004[0x174];
};
struct BillboardView_1408D3740
{
    unsigned int nView;                     // 0x000
    char aUnknown004[0x14];
    Indices_1408D3740 tIndices;              // 0x018
    char aUnknown038[0x1B8];
};
struct StreamViews_1408D3740
{
    StreamView_1408D3740* pData;
    unsigned int nCount;
    unsigned int nCapacity;

    __forceinline void Clear()
    {
        sub_00000001408D2730(reinterpret_cast<Owner_1408D2730*>(pData), 0, nCount);
        nCount = 0;
    }
};
struct BillboardViews_1408D3740
{
    BillboardView_1408D3740* pData;
    unsigned int nCount;
    unsigned int nCapacity;
};
bool sub_00000001409580F0(void* pSetup, void* pUnused, void* pUnused2, BillboardViews_1408D3740* pViews, const Needs_1408D3740* pNeeds);   // 0x00000001409580F0

struct Batch_1408D3740
{
    char aUnknown000[8];
    char aSetup[0x1D9];                     // 0x008
    bool bGpu;                              // 0x1E1
    char aUnknown1E2[6];
    Needs_1408D3740 tNeeds;                  // 0x1E8
    char aUnknown210[0x134];
    unsigned int nMode;                     // 0x344
    char aBillboarder[0x170];               // 0x348
    char aStreamer[0xD8];                   // 0x4B8
    BillboardViews_1408D3740 tBillboardViews;  // 0x590
    int nSortMode;                          // 0x5A0
    char aUnknown5A4[0xC];
    Indices_1408D3740 tIndices;              // 0x5B0
    char aUnknown5D0[0x140];
    char aGeometry[0x78];                   // 0x710
    char aTexcoords[0x38];                  // 0x788
    char aFields[0x18];                     // 0x7C0
    bool b7D8;                              // 0x7D8
    void* pBillboarder;                     // 0x7E0
    StreamViews_1408D3740 tStreamViews;      // 0x7E8
    bool bSorted;                           // 0x7F8
    char aUnknown7F9[0xF];
    Indices_1408D3740 tStreamIndices;        // 0x808
    char aUnknown828[0x140];
    char aStreams[0x70];                    // 0x968
    char aFields2[0x10];                    // 0x9D8
    bool b9E8;                              // 0x9E8
    char aUnknown9E9[7];
    char aExtra[0x10];                      // 0x9F0
    void* pStreamer;                        // 0xA00

    __forceinline bool HasStreams() const { return nMode > 0 && !bGpu; }
    __forceinline bool HasBillboards() const { return (int)nMode == 0; }

    bool Allocate();
};

// Clears what the last frame left, makes an entry for each view that wants the batch, and gets the buffers. Batches drawn as
// streams get none here.
// 0x00000001408D3740
bool Batch_1408D3740::Allocate()
{
    const unsigned int nViews = tNeeds.nViews;
    if (HasStreams())
    {
        bSorted = false;
        tStreamIndices.Clear();
        new (aStreams) StreamJob_1408D3740;
        new (aFields2) Stream_1408D3740;
        new (aExtra) Slot_1408D3740;
        StreamViews_1408D3740& tMy = tStreamViews; sub_00000001408D2730(reinterpret_cast<Owner_1408D2730*>(tMy.pData), 0, tMy.nCount);
        tMy.nCount = 0;
        pStreamer = aStreamer;
        b9E8 = false;
        if (!sub_00000001408D9D60(reinterpret_cast<TripleArray_1408DCAB0*>(&tStreamViews), nViews))
            return false;
        for (unsigned int i = 0; i < nViews; ++i)
            tStreamViews.pData[i].nView = tNeeds.pViews[i].nView;
        return false;
    }
    if (HasBillboards())
    {
        new (aFields) FieldJob_1408D3740;
        new (aTexcoords) TexcoordJob_1408D3740;
        nSortMode = -1;
        tIndices.Clear();
        sub_00000001408B8BF0(reinterpret_cast<Object_00000001408B8BF0*>(aGeometry));
        BillboardViews_1408D3740& tViews = tBillboardViews;
        sub_00000001408D27C0(reinterpret_cast<Item_1408D9C90*>(tViews.pData), 0, tViews.nCount);
        tViews.nCount = 0;
        pBillboarder = aBillboarder;
        b7D8 = false;
        if (!sub_00000001408D9C90(reinterpret_cast<Array_1408D9C90*>(&tViews), nViews))
            return false;
        const Needs_1408D3740& tMyNeeds = tNeeds;
        for (unsigned int i = 0; i < nViews; ++i)
        {
            tViews.pData[i].nView = tMyNeeds.pViews[i].nView;
        }
        if (!sub_00000001409580F0(aSetup, nullptr, nullptr, &tViews, &tMyNeeds))
            return false;
        if (b7D8)
        {
            if (!tIndices.IsEmpty())
                tIndices.bLocal = true;
            for (BillboardView_1408D3740 *pView = tViews.pData, *pEnd = pView + tViews.nCount; pView != pEnd; ++pView)
            {
                if (!pView->tIndices.IsEmpty())
                    pView->tIndices.bLocal = true;
            }
        }
        return true;
    }
    return false;
}
