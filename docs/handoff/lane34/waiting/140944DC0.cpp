#include <cstddef>

struct Vector3_140944DC0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_140944DC0
{
    Vector3_140944DC0 vMin;                       // 0x00
    Vector3_140944DC0 vMax;                       // 0x0C
};
template <class T>
struct View_140944DC0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_140944DC0() {}
    template <class U>
    View_140944DC0(const View_140944DC0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
template <class T>
struct StridedView_140944DC0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    template <class U>
    StridedView_140944DC0(const View_140944DC0<U>& tView) : pData(tView.pData), nCount(tView.nCount), nStride(sizeof(T)) {}
};
struct Material_140944DC0
{
    int nKind;                              // 0x00
};
struct Item_140944DC0
{
    char aUnknown00[0x10];
    Material_140944DC0 tMaterial;                 // 0x10
};
struct Stream_140944DC0;
// What the buffers of a batch must hold.
struct Request_140944DC0
{
    unsigned int nVertexFlags;              // 0x00
    void* pStreams;                         // 0x08
    unsigned int nStreams;                  // 0x10
    char aUnknown14[0x20 - 0x14];
    unsigned int nIndexFlags;               // 0x20
    char aUnknown24[4];
    unsigned int nItems;                    // 0x28
    unsigned int nVertices;                 // 0x2C
    unsigned int nIndices;                  // 0x30
    char aUnknown34[0x48 - 0x34];
    bool bSorted;                           // 0x48
    bool bPerView;                          // 0x49
    bool bDynamic;                          // 0x4A
    Box_140944DC0 tBox;                           // 0x4C
    View_140944DC0<const Item_140944DC0* const> tItems; // 0x68
    View_140944DC0<const void* const> tPages;     // 0x78

    void Clear()
    {
        nVertexFlags = 0;
        pStreams = nullptr;
        nStreams = 0;
        nIndexFlags = 0;
        nItems = 0;
        nVertices = 0;
        nIndices = 0;
        bSorted = false;
        bPerView = false;
        bDynamic = false;
    }
};
struct Mesher_140944DC0
{
    char aUnknown000[0x12C];
    unsigned int nVertices;                 // 0x12C
    unsigned int nIndices;                  // 0x130
    char aUnknown134[0x170 - 0x134];

    bool sub_0000000140EDFDB0(const View_140944DC0<const Item_140944DC0* const>& tItems);   // 0x0000000140EDFDB0
};
struct Billboarder_140944DC0
{
    char aUnknown000[0x5C];
    unsigned int nItems;                    // 0x5C

    bool sub_0000000140EDBCA0(const StridedView_140944DC0<const Item_140944DC0* const>& tItems);   // 0x0000000140EDBCA0
};
struct Buffers_140944DC0;
bool sub_00000001409CA5E0(Buffers_140944DC0* pThis, void* pContext, const Request_140944DC0& tRequest, const void* pViews, unsigned int nKind);   // 0x00000001409CA5E0
struct Buffers_140944DC0
{
};
struct Batch_140944DC0
{
    void* pOwner;                           // 0x000
    Buffers_140944DC0 tBuffers;                   // 0x008
    char aUnknown009[0x1E1 - 0x9];
    bool bGpu;                              // 0x1E1
    Request_140944DC0 tRequest;                   // 0x1E8
    View_140944DC0<Item_140944DC0*> tItems;             // 0x270
    View_140944DC0<void*> tPages;                 // 0x280
    char aUnknown290[0x314 - 0x290];
    unsigned int nItems;                    // 0x314
    Box_140944DC0 tBox;                           // 0x318
    char aUnknown330[0x334 - 0x330];
    bool bDynamic;                          // 0x334
    char aUnknown335[0x338 - 0x335];
    bool bSorted;                           // 0x338
    bool bPerView;                          // 0x339
    unsigned int nVertices;                 // 0x33C
    unsigned int nIndices;                  // 0x340
    int nMode;                              // 0x344
    Mesher_140944DC0 tMesher;                     // 0x348
    Billboarder_140944DC0 tBillboarder;           // 0x4B8

    bool Setup(void* pContext, const View_140944DC0<void*>& tViews, bool bSort);
};

bool sub_000000014094DBE0(const Material_140944DC0& tMaterial, const View_140944DC0<void*>& tViews, Request_140944DC0& tRequest, bool bSort);   // 0x000000014094DBE0
// iblis: differs the same object under the type this unit uses
bool sub_000000014094DDE0(const Material_140944DC0& tMaterial, const View_140944DC0<void*>& tViews, Request_140944DC0& tRequest, bool bSort);   // 0x000000014094DDE0
// iblis: differs the same object under the type this unit uses

// Works out what the batch needs for its items and views, then gets the buffers for it. Returns false when a step
// fails, or when the batch needs views and there are none.
// 0x0000000140944DC0
bool Batch_140944DC0::Setup(void* pContext, const View_140944DC0<void*>& tViews, bool bSort)
{
    if (bPerView && tViews.IsEmpty())
        return false;
    bSorted = bSort;

    tRequest.Clear();
    tRequest.bPerView = bPerView;
    tRequest.bDynamic = bDynamic;
    tRequest.tItems = tItems;
    tRequest.tPages = tPages;
    tRequest.tBox = tBox;

    if (nMode == 0)
    {
        if (!tMesher.sub_0000000140EDFDB0(tItems))
            return false;
        nVertices = tMesher.nVertices;
        nIndices = tMesher.nIndices;
        if (!sub_000000014094DBE0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else if (nMode == 2 || nMode == 3)
    {
        nVertices = nItems;
        nIndices = nItems;
        if (!bGpu && !tBillboarder.sub_0000000140EDBCA0(tItems))
            return false;
        if (!sub_000000014094DDE0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else if (!bGpu)
    {
        if (!tBillboarder.sub_0000000140EDBCA0(tItems))
            return false;
        nItems = tBillboarder.nItems;
        nVertices = nItems;
        nIndices = nItems;
        if (!sub_000000014094DDE0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
        if (!sub_000000014094DBE0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else
    {
        if (!sub_000000014094DBE0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }

    tRequest.nVertices = nVertices;
    tRequest.nIndices = nIndices;
    tRequest.nItems = nItems;
    // The callee never reads its last two parameters, so the original has no code for them: the values here are a guess.
    if (!sub_00000001409CA5E0(&tBuffers, pContext, tRequest, nullptr, 0))
        return false;
    return true;
}
