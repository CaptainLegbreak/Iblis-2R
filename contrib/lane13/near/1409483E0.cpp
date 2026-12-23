#include <cstddef>

struct Vector3_1409483E0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_1409483E0
{
    Vector3_1409483E0 vMin;                       // 0x00
    Vector3_1409483E0 vMax;                       // 0x0C
};
template <class T>
struct View_1409483E0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_1409483E0() {}
    template <class U>
    View_1409483E0(const View_1409483E0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
extern int g_0000000141D38140;       // 0x0000000141D38140
struct Item_1409483E0
{
    char aUnknown00[0x20];
    View_1409483E0<void*> tStreams;               // 0x20
    char aUnknown30[0x5C - 0x30];
    int nIndex;                             // 0x5C
};
struct Stream_1409483E0;
// What the buffers of a batch must hold.
struct Request_1409483E0
{
    unsigned int nVertexFlags;              // 0x00
    View_1409483E0<const void* const> tStreams;   // 0x08
    char aUnknown18[0x20 - 0x18];
    unsigned int nIndexFlags;               // 0x20
    char aUnknown24[4];
    unsigned int nItems;                    // 0x28
    unsigned int nVertices;                 // 0x2C
    unsigned int nIndices;                  // 0x30
    char aUnknown34[4];
    View_1409483E0<const Item_1409483E0* const> tPicked;   // 0x38
    bool bSorted;                           // 0x48
    bool bPerView;                          // 0x49
    bool bDynamic;                          // 0x4A
    Box_1409483E0 tBox;                           // 0x4C
    View_1409483E0<const Item_1409483E0* const> tItems; // 0x68
    View_1409483E0<const void* const> tPages;     // 0x78

    void UseStreams(View_1409483E0<const Item_1409483E0* const> tDrawn)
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
struct Picker_1409483E0
{
    char aUnknown00[0x50];
    View_1409483E0<Item_1409483E0* const> tItems;       // 0x50
    bool bAnyIndexed;                       // 0x60

    bool sub_0000000140EE3940(View_1409483E0<const Item_1409483E0* const> tItems);   // 0x0000000140EE3940
};
struct Sorter_1409C78C0;
void sub_00000001409C78C0(Sorter_1409C78C0* pThis, unsigned int nCount);   // 0x00000001409C78C0
struct Order_1409483E0
{
    char aUnknown00[0x18];
    View_1409483E0<const Item_1409483E0* const> tPicked;   // 0x18
    char aUnknown28[0x38 - 0x28];
    bool bSorted;                                          // 0x38
};
struct Buffers_1409483E0;
bool sub_00000001409CA5E0(Buffers_1409483E0* pThis, void* pContext, const Request_1409483E0& tRequest, const void* pViews, unsigned int nKind);   // 0x00000001409CA5E0
struct Buffers_1409483E0
{
    char aUnknown00[0x48];
    unsigned int nCapacity;                 // 0x048
    char aUnknown4C[0x1C0 - 0x4C];
    Order_1409483E0 tOrder;                 // 0x1C0

    bool Prepare(void* pContext, const Request_1409483E0& tRequest, const void* pViews, unsigned int nKind)
    {
        const bool bDone = sub_00000001409CA5E0(this, pContext, tRequest,(const void*)(this),(unsigned int)(this));
        tOrder.bSorted = tRequest.bSorted;
        tOrder.tPicked = tRequest.tPicked;
        sub_00000001409C78C0(reinterpret_cast<Sorter_1409C78C0*>(&tOrder), nCapacity);
        return bDone;
    }
};
struct Batch_1409483E0
{
    void* pOwner;                           // 0x000
    Buffers_1409483E0 tBuffers;             // 0x008
    char aUnknown208[1];
    bool bGpu;                              // 0x209
    Request_1409483E0 tRequest;             // 0x210
    View_1409483E0<Item_1409483E0*> tItems; // 0x298
    View_1409483E0<void*> tPages;           // 0x2A8
    char aUnknown2B8[0x334 - 0x2B8];
    unsigned int nItems;                    // 0x334
    Box_1409483E0 tBox;                     // 0x338
    char aUnknown350[0x354 - 0x350];
    bool bDynamic;                          // 0x354
    Picker_1409483E0 tPicker;               // 0x358
    char aUnknown3C0[0x440 - 0x3C0];
    bool bSorted;                           // 0x440

    bool Setup(void* pContext, const View_1409483E0<void*>& tViews, bool bSort);
};

// Works out what the batch needs for its items, then gets the buffers for it. Returns false when a step fails.
// 0x00000001409483E0
bool Batch_1409483E0::Setup(void* pContext, const View_1409483E0<void*>& tViews, bool bSort)
{
    if (!bGpu)
    {
        if (!tPicker.sub_0000000140EE3940(tItems))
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
            tRequest.bSorted |= tItems.pData[i]->nIndex != g_0000000141D38140;
    }
    if (tRequest.bDynamic)
        tRequest.UseStreams(tItems);

    // The callee never reads its last two parameters, so the original has no code for them: the values here are guesses.
    if (!tBuffers.Prepare(pContext, tRequest, &tViews, (unsigned int)(unsigned long long)pContext))
        return false;
    return true;
}
