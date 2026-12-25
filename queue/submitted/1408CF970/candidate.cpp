// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Buffer_14077C8A0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407736C0(Buffer_14077C8A0* pArray, unsigned int nCount);   // 0x00000001407736C0

struct UIntArray_1408CF970 : Buffer_14077C8A0
{
    // Appends a value and returns its position, or the invalid one when the storage can't grow.
    __forceinline Index Add(const unsigned int& nValue)
    {
        const unsigned int nIndex = nSize;
        const unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewCapacity;
            if (!nNewSize)
                nNewCapacity = 8;
            else
            {
                nNewCapacity = nNewSize + nNewSize / 2 + 8;
                if (nNewCapacity < nNewSize)
                    return (*(Index*)&g_0000000141C48F60);
            }
            if (!sub_00000001407736C0(this, nNewCapacity))
                return (*(Index*)&g_0000000141C48F60);
        }
        nSize = nNewSize;
        new ((unsigned int*)pData + nIndex) unsigned int(nValue);
        return Index{ (int)nIndex };
    }
};

struct EntryArray_1408CE160;
struct Owner_1408D5C10
{
    bool AddEntry(EntryArray_1408CE160& tEntries) const;   // 0x00000001408D5C10
};

// A view of the scene.
struct View_1408CF970
{
    char aUnknown00[0x48];
    bool bSliced;                           // 0x48
    char aUnknown49[3];
    unsigned int nMaxSlices;                // 0x4C
};
struct Views_1408CF970
{
    const View_1408CF970* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};
// Memory and how many elements it holds.
struct Span_1408CF970
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline Span_1408CF970() : pData(nullptr), nCount(0) {}
    __forceinline Span_1408CF970(void* p, unsigned int n) : pData(p), nCount(n) {}
};
// The sort keys and indices of one view.
struct Sorted_1408CF970
{
    int nState;                             // 0x000
    char aUnknown004[0x1C];
    bool bLargeIndices;                     // 0x020
    char aUnknown021[0x13F];
    void* pMemory;                          // 0x160
};
struct PerView_1408CF970
{
    unsigned int nView;                     // 0x000
    Sorted_1408CF970 tSorted;               // 0x008
    char aUnknown170[0x80];
};

struct Batch_1408CF970;
bool sub_00000001408D8B60(const Batch_1408CF970* pBatch, const Views_1408CF970& tViews, unsigned int nView, const Sorted_1408CF970& tSorted,
                          EntryArray_1408CE160& tEntries, UIntArray_1408CF970& tMasks);   // 0x00000001408D8B60
bool sub_00000001408D9170(const Batch_1408CF970* pBatch, const Views_1408CF970& tViews, unsigned int nView, const Sorted_1408CF970& tSorted,
                          EntryArray_1408CE160& tEntries, UIntArray_1408CF970& tMasks);   // 0x00000001408D9170
bool sub_00000001408D5CE0(const Batch_1408CF970* pBatch, const Views_1408CF970& tViews, unsigned int nView, Span_1408CF970 tKeys,
                          EntryArray_1408CE160& tEntries, UIntArray_1408CF970& tMasks);   // 0x00000001408D5CE0

struct Batch_1408CF970
{
    char aUnknown000[0x46C];
    unsigned char nFlags;                   // 0x46C
    char aUnknown2CD[0x104];
    bool bSorted;                           // 0x571
    bool bReady;                            // 0x572
    char aUnknown3D3[0x9D];
    unsigned int nParticles;                // 0x610
    char aUnknown474[0x11C];
    PerView_1408CF970* pViews;              // 0x730
    unsigned int nViews;                    // 0x738

    __forceinline const PerView_1408CF970* FindView(unsigned int nView) const
    {
        const PerView_1408CF970* pFound = nullptr;
        for (unsigned int i = 0; i < nViews; ++i)
        {
            if (pViews[i].nView == nView)
            {
                pFound = &pViews[i];
                break;
            }
        }
        return pFound;
    }
    __forceinline bool HasKeys(const Sorted_1408CF970& t) const { return t.nState >= 0 ? t.nState != 0 : bReady; }
    // The sort keys of a view, none when there are none yet.
    __forceinline Span_1408CF970 Keys(const Sorted_1408CF970& t) const
    {
        if (HasKeys(t))
            return Span_1408CF970(t.pMemory, nParticles);
        return Span_1408CF970();
    }
    bool AddEntries(const Views_1408CF970& tViews, EntryArray_1408CE160& tEntries, UIntArray_1408CF970& tMasks) const;
};

// Adds the batch's draw calls for every view: in slices where the view asks for them, and otherwise as one, with the view's bit added
// to the masks. False when an array can't grow.
// 0x00000001408CF970
bool Batch_1408CF970::AddEntries(const Views_1408CF970& tViews, EntryArray_1408CE160& tEntries, UIntArray_1408CF970& tMasks) const
{
    const unsigned char nTheFlags = nFlags;
    const unsigned int nCount = tViews.nCount;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (tViews.pData[i].bSliced && tViews.pData[i].nMaxSlices > 0 && (nTheFlags & 2))
        {
            const PerView_1408CF970* const pView = FindView(i);
            if (bSorted)
            {
                if (pView->tSorted.bLargeIndices)
                {
                    if (!sub_00000001408D8B60(this, tViews, i, pView->tSorted, tEntries, tMasks))
                        return false;
                }
                else if (!sub_00000001408D9170(this, tViews, i, pView->tSorted, tEntries, tMasks))
                    return false;
            }
            else
            {
                const Span_1408CF970 tKeys = Keys(pView->tSorted);
                if (!sub_00000001408D5CE0(this, tViews, i, tKeys, tEntries, tMasks))
                    return false;
            }
        }
        else
        {
            if (!reinterpret_cast<const Owner_1408D5C10*>(this)->AddEntry(tEntries))
                return false;
            if (tMasks.Add(1u << i).nValue == (*(Index*)&g_0000000141C48F60).nValue)
                return false;
        }
    }
    return true;
}
