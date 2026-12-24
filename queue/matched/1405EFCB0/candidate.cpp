struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405EFCB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)
    unsigned long long a18[2];      // 0x18

    ~Element_1405EFCB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Deque_1405EFCB0;

struct Iterator_1405EFCB0
{
    const Deque_1405EFCB0* pOwner;
    unsigned long long nOffset;

    Element_1405EFCB0& operator*() const;
    Iterator_1405EFCB0 operator++()
    {
        ++nOffset;
        return *this;
    }
    bool operator!=(Iterator_1405EFCB0 tOther) const { return nOffset != tOther.nOffset; }
};

inline void DestroyRange_1405EFCB0(Iterator_1405EFCB0 tFirst, Iterator_1405EFCB0 tLast)
{
    if (tFirst != tLast)
    {
        Iterator_1405EFCB0 tCurrent = tFirst;
        do
        {
            (*tCurrent).~Element_1405EFCB0();
            tCurrent = ++tFirst;
        } while (tFirst != tLast);
    }
}

struct Deque_1405EFCB0
{
    void* pProxy;                               // 0x00
    Element_1405EFCB0** ppMap;                  // 0x08 (blocks of 8)
    unsigned long long nMapSize;                // 0x10
    unsigned long long nOffset;                 // 0x18
    unsigned long long nSize;                   // 0x20

    Iterator_1405EFCB0 Begin() const { Iterator_1405EFCB0 t = { this, nOffset }; return t; }
    Iterator_1405EFCB0 End() const { Iterator_1405EFCB0 t = { this, nOffset + nSize }; return t; }
    void Clear()
    {
        Iterator_1405EFCB0 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
        if (it != itEnd)
        {
            Iterator_1405EFCB0 tCurrent = it;
            do
            {
                (*tCurrent).~Element_1405EFCB0();
                tCurrent = ++it;
            } while (it != itEnd);
        }
        nOffset = 0;
        nSize = 0;
    }
};

inline Element_1405EFCB0& Iterator_1405EFCB0::operator*() const
{
    return pOwner->ppMap[(nOffset >> 3) & (pOwner->nMapSize - 1)][nOffset & 7];
}

struct Owner_1405EFCB0
{
    unsigned char pad00000[0xBA308];
    unsigned long long nBA308;                  // 0xBA308
    unsigned char padBA310[0xC3A68 - 0xBA310];
    Deque_1405EFCB0 tQueue;                     // 0xC3A68
};

// Resets the counter at +0xBA308 and empties the queue of buffers, freeing each owned one.
// 0x00000001405EFCB0
void sub_00000001405EFCB0(Owner_1405EFCB0* pThis)
{
    pThis->nBA308 = 0;
    pThis->tQueue.Clear();
}
