#include <cstddef>

struct Vector3_140945DB0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_140945DB0
{
    Vector3_140945DB0 vMin;                       // 0x00
    Vector3_140945DB0 vMax;                       // 0x0C
};
template <class T>
struct View_140945DB0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_140945DB0() {}
    template <class U>
    View_140945DB0(const View_140945DB0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
template <class T>
struct StridedView_140945DB0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    template <class U>
    StridedView_140945DB0(const View_140945DB0<U>& tView) : pData(tView.pData), nCount(tView.nCount), nStride(sizeof(T)) {}
};
struct Material_140945DB0
{
    int nKind;                              // 0x00
};
struct Item_140945DB0
{
    char aUnknown00[0x10];
    Material_140945DB0 tMaterial;                 // 0x10
};
struct Stream_140945DB0;
// What the buffers of a batch must hold.
struct Request_140945DB0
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
    Box_140945DB0 tBox;                           // 0x4C
    View_140945DB0<const Item_140945DB0* const> tItems; // 0x68
    View_140945DB0<const void* const> tPages;     // 0x78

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
struct Mesher_140945DB0
{
    char aUnknown000[0x12C];
    unsigned int nVertices;                 // 0x12C
    unsigned int nIndices;                  // 0x130
    char aUnknown134[0x170 - 0x134];

    bool sub_0000000140EDFDB0(const View_140945DB0<const Item_140945DB0* const>& tItems);   // 0x0000000140EDFDB0
};
struct Billboarder_140945DB0
{
    char aUnknown000[0x5C];
    unsigned int nItems;                    // 0x5C

    bool sub_0000000140EDBCA0(const StridedView_140945DB0<const Item_140945DB0* const>& tItems);   // 0x0000000140EDBCA0
};
struct Buffers_140945DB0
{
    bool sub_00000001409D1B90(void* pContext, const Request_140945DB0& tRequest, const void* pViews, unsigned int nKind);   // 0x00000001409D1B90
};
struct Batch_140945DB0
{
    void* pOwner;                           // 0x000
    Buffers_140945DB0 tBuffers;                   // 0x008
    char aUnknown009[0x4A1 - 0x9];
    bool bGpu;                              // 0x4A1
    Request_140945DB0 tRequest;                   // 0x4A8
    View_140945DB0<Item_140945DB0*> tItems;             // 0x530
    View_140945DB0<void*> tPages;                 // 0x540
    char aUnknown550[0x5D4 - 0x550];
    unsigned int nItems;                    // 0x5D4
    Box_140945DB0 tBox;                           // 0x5D8
    char aUnknown5F0[0x5F4 - 0x5F0];
    bool bDynamic;                          // 0x5F4
    char aUnknown5F5[0x5F8 - 0x5F5];
    bool bSorted;                           // 0x5F8
    bool bPerView;                          // 0x5F9
    unsigned int nVertices;                 // 0x5FC
    unsigned int nIndices;                  // 0x600
    int nMode;                              // 0x604
    Mesher_140945DB0 tMesher;                     // 0x608
    Billboarder_140945DB0 tBillboarder;           // 0x778

    bool Setup(void* pContext, const View_140945DB0<void*>& tViews, bool bSort);
};

bool sub_000000014094DBE0(const Material_140945DB0& tMaterial, const View_140945DB0<void*>& tViews, Request_140945DB0& tRequest, bool bSort);   // 0x000000014094DBE0
bool sub_000000014094DDE0(const Material_140945DB0& tMaterial, const View_140945DB0<void*>& tViews, Request_140945DB0& tRequest, bool bSort);   // 0x000000014094DDE0

// Works out what the batch needs for its items and views, then gets the buffers for it. Returns false when a step
// fails, or when the batch needs views and there are none.
// 0x0000000140945DB0
bool Batch_140945DB0::Setup(void* pContext, const View_140945DB0<void*>& tViews, bool bSort)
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
    // The callee never reads its last but one parameter, so the original has no code for it: the value here is a guess.
    if (!tBuffers.sub_00000001409D1B90(pContext, tRequest, tViews.pData, 0))
        return false;
    return true;
}
