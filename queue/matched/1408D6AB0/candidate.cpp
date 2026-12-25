#include <cstddef>

struct Vector3_1408D6AB0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_1408D6AB0
{
    Vector3_1408D6AB0 vMin;                       // 0x00
    Vector3_1408D6AB0 vMax;                       // 0x0C
};
template <class T>
struct View_1408D6AB0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_1408D6AB0() {}
    template <class U>
    View_1408D6AB0(const View_1408D6AB0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
extern int g_0000000141C48F60;       // 0x0000000141C48F60
struct Item_1408D6AB0
{
    char aUnknown00[0x20];
    View_1408D6AB0<void*> tStreams;               // 0x20
    char aUnknown30[0x5C - 0x30];
    int nIndex;                             // 0x5C
};
struct Stream_1408D6AB0;
// What the buffers of a batch must hold.
struct Request_1408D6AB0
{
    unsigned int nVertexFlags;              // 0x00
    View_1408D6AB0<const void* const> tStreams;   // 0x08
    char aUnknown18[0x20 - 0x18];
    unsigned int nIndexFlags;               // 0x20
    char aUnknown24[4];
    unsigned int nItems;                    // 0x28
    unsigned int nVertices;                 // 0x2C
    unsigned int nIndices;                  // 0x30
    char aUnknown34[4];
    View_1408D6AB0<const Item_1408D6AB0* const> tPicked;   // 0x38
    bool bSorted;                           // 0x48
    bool bPerView;                          // 0x49
    bool bDynamic;                          // 0x4A
    Box_1408D6AB0 tBox;                           // 0x4C
    View_1408D6AB0<const Item_1408D6AB0* const> tItems; // 0x68
    View_1408D6AB0<const void* const> tPages;     // 0x78

    void UseStreams(View_1408D6AB0<const Item_1408D6AB0* const> tDrawn)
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
struct Picker_1408D6AB0
{
    char aUnknown00[0x50];
    View_1408D6AB0<Item_1408D6AB0* const> tItems;       // 0x50
    bool bAnyIndexed;                       // 0x60

    bool sub_0000000140E5F670(View_1408D6AB0<const Item_1408D6AB0* const> tItems);   // 0x0000000140E5F670
};
struct Vector_140954CB0
{
    void Resize(unsigned long long nCount);   // 0x0000000140954CB0
};
struct Order_1408D6AB0
{
    char aUnknown00[0x18];
    View_1408D6AB0<const Item_1408D6AB0* const> tPicked;   // 0x18
    char aUnknown28[0x38 - 0x28];
    bool bSorted;                                          // 0x38
};
struct Buffers_1408D6AB0;
bool sub_00000001409579D0(Buffers_1408D6AB0* pThis, void* pContext, const Request_1408D6AB0& tRequest, const void* pViews, unsigned int nKind);   // 0x00000001409579D0
// iblis: differs the same object, seen through the types this unit names
struct Buffers_1408D6AB0
{
    char aUnknown00[0x48];
    unsigned int nCapacity;                 // 0x048
    char aUnknown4C[0x1C0 - 0x4C];
    Order_1408D6AB0 tOrder;                 // 0x1C0

    bool Prepare(void* pContext, const Request_1408D6AB0& tRequest)
    {
        // the last two arguments are never read, so the link dropped them: what the original passed isn't known
        const bool bDone = sub_00000001409579D0(this, pContext, tRequest, nullptr, 0);
        tOrder.bSorted = tRequest.bSorted;
        tOrder.tPicked = tRequest.tPicked;
        reinterpret_cast<Vector_140954CB0*>(&tOrder)->Resize(nCapacity);
        return bDone;
    }
};
struct Batch_1408D6AB0
{
    void* pOwner;                           // 0x000
    Buffers_1408D6AB0 tBuffers;             // 0x008
    char aUnknown208[1];
    bool bGpu;                              // 0x209
    Request_1408D6AB0 tRequest;             // 0x210
    View_1408D6AB0<Item_1408D6AB0*> tItems; // 0x298
    View_1408D6AB0<void*> tPages;           // 0x2A8
    char aUnknown2B8[0x334 - 0x2B8];
    unsigned int nItems;                    // 0x334
    Box_1408D6AB0 tBox;                     // 0x338
    char aUnknown350[0x354 - 0x350];
    bool bDynamic;                          // 0x354
    Picker_1408D6AB0 tPicker;               // 0x358
    char aUnknown3C0[0x440 - 0x3C0];
    bool bSorted;                           // 0x440

    bool Setup(void* pContext, const View_1408D6AB0<void*>& tViews, bool bSort);
};

// Works out what the batch needs for its items, then gets the buffers for it. Returns false when a step fails.
// 0x00000001408D6AB0
bool Batch_1408D6AB0::Setup(void* pContext, const View_1408D6AB0<void*>& tViews, bool bSort)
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

    // The callee never reads its last two parameters, so the original has no code for them: the values here are guesses.
    if (!tBuffers.Prepare(pContext, tRequest))
        return false;
    return true;
}
