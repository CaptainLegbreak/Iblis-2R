#include <cstddef>

struct Vector3_140947BE0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct Box_140947BE0
{
    Vector3_140947BE0 vMin;                       // 0x00
    Vector3_140947BE0 vMax;                       // 0x0C
};
template <class T>
struct View_140947BE0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08

    View_140947BE0() {}
    template <class U>
    View_140947BE0(const View_140947BE0<U>& tOther) : pData(tOther.pData), nCount(tOther.nCount) {}
    bool IsEmpty() const { return pData == nullptr || nCount == 0; }
};
extern int g_0000000141D38140;       // 0x0000000141D38140
struct Item_140947BE0
{
    char aUnknown00[0x20];
    View_140947BE0<void*> tStreams;               // 0x20
    char aUnknown30[0x5C - 0x30];
    int nIndex;                             // 0x5C
};
struct Stream_140947BE0;
// What the buffers of a batch must hold.
struct Request_140947BE0
{
    unsigned int nVertexFlags;              // 0x00
    View_140947BE0<const void* const> tStreams;   // 0x08
    char aUnknown18[0x20 - 0x18];
    unsigned int nIndexFlags;               // 0x20
    char aUnknown24[4];
    unsigned int nItems;                    // 0x28
    unsigned int nVertices;                 // 0x2C
    unsigned int nIndices;                  // 0x30
    char aUnknown34[4];
    View_140947BE0<const Item_140947BE0* const> tPicked;   // 0x38
    bool bSorted;                           // 0x48
    bool bPerView;                          // 0x49
    bool bDynamic;                          // 0x4A
    Box_140947BE0 tBox;                           // 0x4C
    View_140947BE0<const Item_140947BE0* const> tItems; // 0x68
    View_140947BE0<const void* const> tPages;     // 0x78

    void UseStreams(View_140947BE0<const Item_140947BE0* const> tDrawn)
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
struct Picker_140947BE0
{
    char aUnknown00[0x50];
    View_140947BE0<Item_140947BE0* const> tItems;       // 0x50
    bool bAnyIndexed;                       // 0x60

    bool sub_0000000140EE3940(View_140947BE0<const Item_140947BE0* const> tItems);   // 0x0000000140EE3940
};
struct Buffers_140947BE0
{
    bool sub_00000001409C3E50(void* pContext, const Request_140947BE0& tRequest);   // 0x00000001409C3E50
};
struct Batch_140947BE0
{
    void* pOwner;                           // 0x000
    Buffers_140947BE0 tBuffers;                   // 0x008
    char aUnknown009[0x1E1 + 0x2A8 - 0x9];
    bool bGpu;                              // 0x1E1
    Request_140947BE0 tRequest;                   // 0x1E8
    View_140947BE0<Item_140947BE0*> tItems;             // 0x270
    View_140947BE0<void*> tPages;                 // 0x280
    char aUnknown290[0x30C - 0x290];
    unsigned int nItems;                    // 0x30C
    Box_140947BE0 tBox;                           // 0x310
    char aUnknown328[0x32C - 0x328];
    bool bDynamic;                          // 0x32C
    Picker_140947BE0 tPicker;                     // 0x5d8
    char aUnknown398[0x418 - 0x398];
    bool bSorted;                           // 0x418

    bool Setup(void* pContext, const View_140947BE0<void*>& tViews, bool bSort);
};

// Works out what the batch needs for its items, then gets the buffers for it. Returns false when a step fails.
// 0x0000000140947BE0
bool Batch_140947BE0::Setup(void* pContext, const View_140947BE0<void*>& tViews, bool bSort)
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
    if (!tBuffers.sub_00000001409C3E50(pContext, tRequest))
        return false;
    return true;
}
