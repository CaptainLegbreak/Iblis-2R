struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer_140845F10
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_140845F10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140845F10
{
    Buffer_140845F10 tFirst;                // 0x000
    char unk0x018[0xA0];                    // 0x018
    Buffer_140845F10 tSecond;               // 0x0B8
    char unk0x0D0[0xA0];                    // 0x0D0
    Buffer_140845F10 tThird;                // 0x170
};


struct Entry_140846840 { Object_140845F10 tPrefix; char tail[0x250-0x188]; };

void sub_0000000140845F10(Object_140845F10*); // 0x0000000140845F10
struct Vector_140846840
{
    Entry_140846840* pBegin;              // 0x00
    Entry_140846840* pEnd;                // 0x08
    Entry_140846840* pCapacity;           // 0x10
};

inline void DestroyRange_140846840(Entry_140846840* pFirst, Entry_140846840* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140845F10(&pFirst->tPrefix);
}
inline void Deallocate_140846840(Entry_140846840* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x0000000140846840
void sub_0000000140846840(Vector_140846840* pVector, Entry_140846840* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Entry_140846840*& rFirst = pVector->pBegin;
    Entry_140846840*& rLast = pVector->pEnd;
    Entry_140846840*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140846840(rFirst, rLast);
        Deallocate_140846840(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


