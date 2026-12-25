#include <cstddef>

struct Vector3_1408D3490
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_1408D3490
{
    Vector3_1408D3490 vMin;                       // 0x00
    Vector3_1408D3490 vMax;                       // 0x0C
};
template <class T>
struct View_1408D3490
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_1408D3490() {}
    template <class U>
    View_1408D3490(const View_1408D3490<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
template <class T>
struct StridedView_1408D3490
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    template <class U>
    StridedView_1408D3490(const View_1408D3490<U>& tView) : pData(tView.pData), nCount(tView.nCount), nStride(sizeof(T)) {}
};
struct Material_1408D3490
{
    int nKind;                              // 0x00
};
struct Item_1408D3490
{
    char aUnknown00[0x10];
    Material_1408D3490 tMaterial;                 // 0x10
};
struct Stream_1408D3490;
// What the buffers of a batch must hold.
struct Request_1408D3490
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
    Box_1408D3490 tBox;                           // 0x4C
    View_1408D3490<const Item_1408D3490* const> tItems; // 0x68
    View_1408D3490<const void* const> tPages;     // 0x78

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
struct Mesher_1408D3490
{
    char aUnknown000[0x12C];
    unsigned int nVertices;                 // 0x12C
    unsigned int nIndices;                  // 0x130
    char aUnknown134[0x170 - 0x134];

    bool sub_0000000140E5BAE0(const View_1408D3490<const Item_1408D3490* const>& tItems);   // 0x0000000140E5BAE0
};
struct Billboarder_1408D3490
{
    char aUnknown000[0x5C];
    unsigned int nItems;                    // 0x5C

    bool sub_0000000140E579D0(const StridedView_1408D3490<const Item_1408D3490* const>& tItems);   // 0x0000000140E579D0
};
struct Buffers_1408D3490;
bool sub_00000001409579D0(Buffers_1408D3490* pThis, void* pContext, const Request_1408D3490& tRequest, const void* pViews, unsigned int nKind);   // 0x00000001409579D0
// iblis: differs the same object, seen through the types this unit names
struct Buffers_1408D3490
{
};
struct Batch_1408D3490
{
    void* pOwner;                           // 0x000
    Buffers_1408D3490 tBuffers;                   // 0x008
    char aUnknown009[0x1E1 - 0x9];
    bool bGpu;                              // 0x1E1
    Request_1408D3490 tRequest;                   // 0x1E8
    View_1408D3490<Item_1408D3490*> tItems;             // 0x270
    View_1408D3490<void*> tPages;                 // 0x280
    char aUnknown290[0x314 - 0x290];
    unsigned int nItems;                    // 0x314
    Box_1408D3490 tBox;                           // 0x318
    char aUnknown330[0x334 - 0x330];
    bool bDynamic;                          // 0x334
    char aUnknown335[0x338 - 0x335];
    bool bSorted;                           // 0x338
    bool bPerView;                          // 0x339
    unsigned int nVertices;                 // 0x33C
    unsigned int nIndices;                  // 0x340
    int nMode;                              // 0x344
    Mesher_1408D3490 tMesher;                     // 0x348
    Billboarder_1408D3490 tBillboarder;           // 0x4B8

    bool Setup(void* pContext, const View_1408D3490<void*>& tViews, bool bSort);
};

bool sub_00000001408DC2B0(const Material_1408D3490& tMaterial, const View_1408D3490<void*>& tViews, Request_1408D3490& tRequest, bool bSort);   // 0x00000001408DC2B0
// iblis: differs the same object under the type this unit uses
bool sub_00000001408DC4B0(const Material_1408D3490& tMaterial, const View_1408D3490<void*>& tViews, Request_1408D3490& tRequest, bool bSort);   // 0x00000001408DC4B0
// iblis: differs the same object under the type this unit uses

// Works out what the batch needs for its items and views, then gets the buffers for it. Returns false when a step
// fails, or when the batch needs views and there are none.
// 0x00000001408D3490
bool Batch_1408D3490::Setup(void* pContext, const View_1408D3490<void*>& tViews, bool bSort)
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
        if (!tMesher.sub_0000000140E5BAE0(tItems))
            return false;
        nVertices = tMesher.nVertices;
        nIndices = tMesher.nIndices;
        if (!sub_00000001408DC2B0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else if (nMode == 2 || nMode == 3)
    {
        nVertices = nItems;
        nIndices = nItems;
        if (!bGpu && !tBillboarder.sub_0000000140E579D0(tItems))
            return false;
        if (!sub_00000001408DC4B0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else if (!bGpu)
    {
        if (!tBillboarder.sub_0000000140E579D0(tItems))
            return false;
        nItems = tBillboarder.nItems;
        nVertices = nItems;
        nIndices = nItems;
        if (!sub_00000001408DC4B0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
        if (!sub_00000001408DC2B0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }
    else
    {
        if (!sub_00000001408DC2B0(tItems.pData[0]->tMaterial, tViews, tRequest, bSorted))
            return false;
    }

    tRequest.nVertices = nVertices;
    tRequest.nIndices = nIndices;
    tRequest.nItems = nItems;
    // The callee never reads its last two parameters, so the original has no code for them: the values here are a guess.
    if (!sub_00000001409579D0(&tBuffers, pContext, tRequest, nullptr, 0))
        return false;
    return true;
}
