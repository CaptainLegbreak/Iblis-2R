#include <cstddef>

struct Vector3_1408D66B0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_1408D66B0
{
    Vector3_1408D66B0 vMin;                       // 0x00
    Vector3_1408D66B0 vMax;                       // 0x0C
};
template <class T>
struct View_1408D66B0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_1408D66B0() {}
    template <class U>
    View_1408D66B0(const View_1408D66B0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
extern int g_0000000141C48F60;       // 0x0000000141C48F60
struct Item_1408D66B0
{
    char aUnknown00[0x20];
    View_1408D66B0<void*> tStreams;               // 0x20
    char aUnknown30[0x5C - 0x30];
    int nIndex;                             // 0x5C
};
struct Stream_1408D66B0;
// What the buffers of a batch must hold.
struct Request_1408D66B0
{
    unsigned int nVertexFlags;              // 0x00
    View_1408D66B0<const void* const> tStreams;   // 0x08
    char aUnknown18[0x20 - 0x18];
    unsigned int nIndexFlags;               // 0x20
    char aUnknown24[4];
    unsigned int nItems;                    // 0x28
    unsigned int nVertices;                 // 0x2C
    unsigned int nIndices;                  // 0x30
    char aUnknown34[4];
    View_1408D66B0<const Item_1408D66B0* const> tPicked;   // 0x38
    bool bSorted;                           // 0x48
    bool bPerView;                          // 0x49
    bool bDynamic;                          // 0x4A
    Box_1408D66B0 tBox;                           // 0x4C
    View_1408D66B0<const Item_1408D66B0* const> tItems; // 0x68
    View_1408D66B0<const void* const> tPages;     // 0x78

    void UseStreams(View_1408D66B0<const Item_1408D66B0* const> tDrawn)
    {
        nVertexFlags = 0x200;
        tStreams = tDrawn.pData[0]->tStreams;
    }
    void Clear()
    {
        nVertexFlags = 0;
        tStreams.pData = nullptr;
        tStreams.nCount = 0;
        nIndexFlags = 0;
        nItems = 0;
        nVertices = 0;
        nIndices = 0;
        bSorted = false;
        bPerView = false;
        bDynamic = false;
    }
};
// Picks one of a set of items by weight.
struct Picker_1408D66B0
{
    char aUnknown00[0x50];
    View_1408D66B0<Item_1408D66B0* const> tItems;       // 0x50
    bool bAnyIndexed;                       // 0x60

    bool sub_0000000140E5F670(View_1408D66B0<const Item_1408D66B0* const> tItems);   // 0x0000000140E5F670
};
struct Buffers_1408D66B0
{
    bool sub_000000014095EF80(void* pContext, const Request_1408D66B0& tRequest, const void* pViews, unsigned int nKind);   // 0x000000014095EF80
};
struct Batch_1408D66B0
{
    void* pOwner;                           // 0x000
    Buffers_1408D66B0 tBuffers;                   // 0x008
    char aUnknown009[0x4A1 - 0x9];
    bool bGpu;                              // 0x4A1
    Request_1408D66B0 tRequest;                   // 0x4A8
    View_1408D66B0<Item_1408D66B0*> tItems;             // 0x530
    View_1408D66B0<void*> tPages;                 // 0x540
    char aUnknown550[0x5CC - 0x550];
    unsigned int nItems;                    // 0x5CC
    Box_1408D66B0 tBox;                           // 0x5D0
    char aUnknown5E8[0x5EC - 0x5E8];
    bool bDynamic;                          // 0x5EC
    Picker_1408D66B0 tPicker;                     // 0x5F0
    char aUnknown658[0x6D8 - 0x658];
    bool bSorted;                           // 0x6D8

    bool Setup(void* pContext, const View_1408D66B0<void*>& tViews, bool bSort);
};

// Works out what the batch needs for its items, then gets the buffers for it. Returns false when a step fails.
// 0x00000001408D66B0
bool Batch_1408D66B0::Setup(void* pContext, const View_1408D66B0<void*>& tViews, bool bSort)
{
    if (!bGpu)
    {
        if (!tPicker.sub_0000000140E5F670(tItems))
            return false;
    }
    bSorted = bSort;

    tRequest.Clear();
    tRequest.bDynamic = bDynamic;
    tRequest.nItems = nItems;
    tRequest.nVertices = nItems;
    tRequest.tItems = tItems;
    tRequest.tPages = tPages;
    tRequest.tBox = tBox;
    tRequest.bSorted = tPicker.bAnyIndexed;
    tRequest.tPicked = tPicker.tItems;
    if (bGpu)
    {
        for (unsigned int i = 0; i < tItems.nCount; ++i)
            tRequest.bSorted |= tItems.pData[i]->nIndex != g_0000000141C48F60;
    }
    if (tRequest.bDynamic)
        tRequest.UseStreams(tItems);

    // The callee never reads its last but one parameter, so the original has no code for it: the value here is a guess.
    if (!tBuffers.sub_000000014095EF80(pContext, tRequest, nullptr, 2))
        return false;
    return true;
}
