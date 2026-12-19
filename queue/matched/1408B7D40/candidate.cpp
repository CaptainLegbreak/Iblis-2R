struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_1408B7390
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_1408B7390()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1408B7390
{
    Buffer_1408B7390 tFirst;                // 0x000
    char unk0x018[0xA0];                    // 0x018
    Buffer_1408B7390 tSecond;               // 0x0B8
    char unk0x0D0[0xA0];                    // 0x0D0
    Buffer_1408B7390 tThird;                // 0x170
};


struct Entry_1408B7D40 { Object_1408B7390 tPrefix; char tail[0x250-0x188]; };

void sub_00000001408B7390(Object_1408B7390*); // 0x00000001408B7390
struct Vector_1408B7D40
{
    Entry_1408B7D40* pBegin;              // 0x00
    Entry_1408B7D40* pEnd;                // 0x08
    Entry_1408B7D40* pCapacity;           // 0x10
};

inline void DestroyRange_1408B7D40(Entry_1408B7D40* pFirst, Entry_1408B7D40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001408B7390(&pFirst->tPrefix);
}
inline void Deallocate_1408B7D40(Entry_1408B7D40* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408B7D40
void sub_00000001408B7D40(Vector_1408B7D40* pVector, Entry_1408B7D40* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Entry_1408B7D40*& rFirst = pVector->pBegin;
    Entry_1408B7D40*& rLast = pVector->pEnd;
    Entry_1408B7D40*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408B7D40(rFirst, rLast);
        Deallocate_1408B7D40(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


