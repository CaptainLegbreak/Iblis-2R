#include <atomic>
// 0x0000000140CA8080  releases every shared pointer in a deque of them (8 per block),
// then every block, then the block map, through the process allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The count block of a shared pointer.
struct RefCount_140CA8080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void Delete();                  // 0x18
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeak;                 // 0x0C
    void Release()
    {
        if (--nUses == 0)
        {
            Destroy();
            if (--nWeak == 0)
                Delete();
        }
    }
};
struct Entry_140CA8080
{
    void* pValue;                           // 0x00
    RefCount_140CA8080* pRefs;              // 0x08
    ~Entry_140CA8080()
    {
        if (pRefs)
            pRefs->Release();
    }
};
struct Deque_140CA8080;
struct Iterator_140CA8080
{
    const Deque_140CA8080* pDeque;
    unsigned long long nOffset;

    Entry_140CA8080& operator*() const;
    Iterator_140CA8080 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_140CA8080 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_140CA8080
{
    Entry_140CA8080** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_140CA8080& Iterator_140CA8080::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// 0x0000000140CA8080
void Deque_140CA8080::Free()
{
    Iterator_140CA8080 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_140CA8080 itCurrent = it;
        do
        {
            Entry_140CA8080* pEntry = &*itCurrent;
            pEntry->~Entry_140CA8080();
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long i = 0; i < nMapSize; ++i)
    {
        void* pBlock = ppMap[i];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    void* pMap = ppMap;
    sub_0000000140BB4BD0()->Free(pMap);
}
