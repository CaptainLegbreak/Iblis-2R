struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14065F670
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)
    unsigned long long a18[2];      // 0x18

    ~Element_14065F670()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Deque_14065F670;

struct Iterator_14065F670
{
    const Deque_14065F670* pOwner;
    unsigned long long nOffset;

    Element_14065F670& operator*() const;
    Iterator_14065F670 operator++()
    {
        ++nOffset;
        return *this;
    }
    bool operator!=(Iterator_14065F670 tOther) const { return nOffset != tOther.nOffset; }
};

inline void DestroyRange_14065F670(Iterator_14065F670 tFirst, Iterator_14065F670 tLast)
{
    if (tFirst != tLast)
    {
        Iterator_14065F670 tCurrent = tFirst;
        do
        {
            (*tCurrent).~Element_14065F670();
            tCurrent = ++tFirst;
        } while (tFirst != tLast);
    }
}

struct Deque_14065F670
{
    void* pProxy;                               // 0x00
    Element_14065F670** ppMap;                  // 0x08 (blocks of 8)
    unsigned long long nMapSize;                // 0x10
    unsigned long long nOffset;                 // 0x18
    unsigned long long nSize;                   // 0x20

    Iterator_14065F670 Begin() const { Iterator_14065F670 t = { this, nOffset }; return t; }
    Iterator_14065F670 End() const { Iterator_14065F670 t = { this, nOffset + nSize }; return t; }
    void Clear()
    {
        Iterator_14065F670 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
        if (it != itEnd)
        {
            Iterator_14065F670 tCurrent = it;
            do
            {
                (*tCurrent).~Element_14065F670();
                tCurrent = ++it;
            } while (it != itEnd);
        }
        nOffset = 0;
        nSize = 0;
    }
};

inline Element_14065F670& Iterator_14065F670::operator*() const
{
    return pOwner->ppMap[(nOffset >> 3) & (pOwner->nMapSize - 1)][nOffset & 7];
}

struct Owner_14065F670
{
    unsigned char pad00000[0xBA308];
    unsigned long long nBA308;                  // 0xBA308
    unsigned char padBA310[0xC3A68 - 0xBA310];
    Deque_14065F670 tQueue;                     // 0xC3A68
};

// Resets the counter at +0xBA308 and empties the queue of buffers, freeing each owned one.
// 0x000000014065F670
void sub_000000014065F670(Owner_14065F670* pThis)
{
    pThis->nBA308 = 0;
    pThis->tQueue.Clear();
}
