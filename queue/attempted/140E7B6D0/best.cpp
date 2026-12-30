// iblis: std:c++17
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Resize_140E7B6D0(void* pMemory, unsigned long long nSize)
{
    if (nSize == 0)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, 0);
            else
                sub_0000000140771F10(pMemory, 0);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

// The number that stands for no entry.
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Index_140E7B6D0
{
    unsigned int nValue;

    Index_140E7B6D0() {}
    Index_140E7B6D0(unsigned int n) : nValue(n) {}
};
inline Index_140E7B6D0 NoIndex() { return *(const Index_140E7B6D0*)&g_0000000141C48F60; }
inline bool operator==(const Index_140E7B6D0& a, const Index_140E7B6D0& b) { return a.nValue == b.nValue; }
inline bool operator!=(const Index_140E7B6D0& a, const Index_140E7B6D0& b) { return a.nValue != b.nValue; }

struct Entry_140E7B6D0
{
    Index_140E7B6D0 tIndex;                 // 0x00

    Entry_140E7B6D0() : tIndex(NoIndex()) {}
    bool operator==(const Entry_140E7B6D0& o) const { return tIndex == o.tIndex; }
    bool IsUsed() const { return tIndex != NoIndex(); }
    bool IsFree() const { return tIndex == NoIndex(); }
};
// Numbers in slots; a slot that holds no number is free and is handed out again.
struct SlotArray_140E7B6D0
{
    Entry_140E7B6D0* pData;                 // 0x00
    unsigned int nBytes;                    // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned int nUsed;                     // 0x10
    unsigned int nFirstFree;                // 0x14

    unsigned int Capacity() const { return nBytes / (unsigned int)sizeof(Entry_140E7B6D0); }
    bool Grow(unsigned int nWanted)
    {
        const unsigned int nOld = Capacity();
        const unsigned int nNew = nWanted + nWanted / 2 + 8;
        const unsigned int nSize = nNew * (unsigned int)sizeof(Entry_140E7B6D0);
        void* const pNew = Resize_140E7B6D0(pData, nSize);
        if (!pNew)
            return false;
        pData = (Entry_140E7B6D0*)pNew;
        nBytes = nSize;
        Entry_140E7B6D0* const pEnd = pData + nNew;
        Entry_140E7B6D0* p = pData + nOld;
        while (p < pEnd)
            new (p++) Entry_140E7B6D0();
        return true;
    }
    bool Find(unsigned int i, unsigned int& n) const
    {
        for (; i < Capacity(); ++i)
        {
            if (pData[i].IsFree())
            {
                n = i;
                return true;
            }
        }
        return false;
    }
    bool Find2(unsigned int nEnd, unsigned int& n) const
    {
        for (n = nFirstFree; n < nEnd; ++n)
        {
            if (pData[n].IsFree())
                return true;
        }
        return false;
    }
    unsigned int Next2(unsigned int i, unsigned int nEnd) const
    {
        for (; i < nEnd; ++i)
            if (pData[i].IsFree())
                break; 
        return i;
    }
    static unsigned int NextSize(unsigned int n) { return n + n / 2 + 8; }
    Entry_140E7B6D0& Get(unsigned int i) { return pData[i]; }
    unsigned int Next(unsigned int i) const
    {
        for (; i < Capacity(); ++i)
        {
            if (pData[i].IsFree())
                break;
        }
        return i;
    }
    Index_140E7B6D0 Allocate();
    Index_140E7B6D0 sub_0000000140E7B6D0(const Entry_140E7B6D0& tValue);   // 0x0000000140E7B6D0
};

inline Index_140E7B6D0 SlotArray_140E7B6D0::Allocate()
{
     const unsigned int nCapacity = Capacity();
    unsigned int nFound;
    if (Find(nFirstFree, nFound))
    {
        unsigned int n = nFirstFree;
        do
            ++n;
        while (n < nCapacity && !pData[n].IsFree());
        nFirstFree = n;
        return nFound;
    }
    const unsigned int nWanted = nCapacity + 1;
    if (!Grow(nWanted))
    {
        nFirstFree = nCapacity;
        return NoIndex();
    }
    nFirstFree = nWanted;
    return nCapacity;
}

// Puts a number into the first free slot, making room when there is none, and returns the slot's index.
// 0x0000000140E7B6D0
Index_140E7B6D0 SlotArray_140E7B6D0::sub_0000000140E7B6D0(const Entry_140E7B6D0& tValue)
{
    const Index_140E7B6D0 tIndex = Allocate();
    if (tIndex != NoIndex())
    {
        pData[tIndex.nValue] = tValue;
        ++nUsed;
    }
    return tIndex;
}
