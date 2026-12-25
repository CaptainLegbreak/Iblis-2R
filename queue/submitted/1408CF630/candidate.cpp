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

struct UIntArray_1408CF630 : Buffer_14077C8A0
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
struct Owner_1408D4A10
{
    bool AddEntry(EntryArray_1408CE160& tEntries) const;   // 0x00000001408D4A10
};

// A view of the scene.
struct View_1408CF630
{
    char aUnknown00[0x48];
    bool bSliced;                           // 0x48
    char aUnknown49[3];
    unsigned int nMaxSlices;                // 0x4C
};
struct Views_1408CF630
{
    const View_1408CF630* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};
// Memory and how many elements it holds.
struct Span_1408CF630
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline Span_1408CF630() : pData(nullptr), nCount(0) {}
    __forceinline Span_1408CF630(void* p, unsigned int n) : pData(p), nCount(n) {}
};
struct PerView_1408CF630
{
    unsigned int nView;                     // 0x000
    char aUnknown004[4];
    bool bKeys;                             // 0x008
    char aUnknown009[0x15F];
    void* pKeys;                            // 0x168
    char aUnknown170[8];
};

struct Batch_1408CF630;
bool sub_00000001408D4AE0(const Batch_1408CF630* pBatch, const Views_1408CF630& tViews, unsigned int nView, Span_1408CF630 tKeys,
                          EntryArray_1408CE160& tEntries, UIntArray_1408CF630& tMasks);   // 0x00000001408D4AE0

struct Batch_1408CF630
{
    char aUnknown000[0x4A1];
    bool bWhole;                            // 0x4A1
    char aUnknown1E2[0xEA];
    unsigned char nFlags;                   // 0x58C
    char aUnknown2CD[0x247];
    unsigned int nParticles;                // 0x7D4
    char aUnknown518[0x2D0];
    PerView_1408CF630* pViews;              // 0xAA8
    unsigned int nViews;                    // 0xAB0

    __forceinline const PerView_1408CF630* FindView(unsigned int nView) const
    {
        const PerView_1408CF630* pFound = nullptr;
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
    // The sort keys of a view, none when there are none yet.
    __forceinline Span_1408CF630 Keys(const PerView_1408CF630& t) const
    {
        if (t.bKeys)
            return Span_1408CF630(t.pKeys, nParticles);
        return Span_1408CF630();
    }
    bool AddEntries(const Views_1408CF630& tViews, EntryArray_1408CE160& tEntries, UIntArray_1408CF630& tMasks) const;
};

// Adds the batch's draw calls for every view: one for each view with the view's bit added to the masks, and in slices where the view
// asks for them and the batch can be cut. False when an array can't grow.
// 0x00000001408CF630
bool Batch_1408CF630::AddEntries(const Views_1408CF630& tViews, EntryArray_1408CE160& tEntries, UIntArray_1408CF630& tMasks) const
{
    const unsigned int nCount = tViews.nCount;
    if (bWhole)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (!reinterpret_cast<const Owner_1408D4A10*>(this)->AddEntry(tEntries))
                return false;
            if (tMasks.Add(1u << i).nValue == (*(Index*)&g_0000000141C48F60).nValue)
                return false;
        }
        return true;
    }
    const unsigned char nTheFlags = nFlags;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (tViews.pData[i].bSliced && tViews.pData[i].nMaxSlices > 0 && (nTheFlags & 2))
        {
            const PerView_1408CF630* const pView = FindView(i);
            const Span_1408CF630 tKeys = Keys(*pView);
            if (!sub_00000001408D4AE0(this, tViews, i, tKeys, tEntries, tMasks))
                return false;
        }
        else
        {
            if (!reinterpret_cast<const Owner_1408D4A10*>(this)->AddEntry(tEntries))
                return false;
            if (tMasks.Add(1u << i).nValue == (*(Index*)&g_0000000141C48F60).nValue)
                return false;
        }
    }
    return true;
}
