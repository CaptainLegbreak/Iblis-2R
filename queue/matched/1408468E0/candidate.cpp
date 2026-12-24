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
struct Shared_14050E050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnk08;
    long nRefCount;                         // 0x0C
};

struct Buffer_14050E050
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14050E050
{
    void* pVtbl;                            // 0x00
    Buffer_14050E050 tFirst;                // 0x08
    char aUnk20[0x68 - 0x20];
    Buffer_14050E050 tSecond;               // 0x68
    char aUnk80[0xC2 - 0x80];
    bool bActive;                           // 0xC2
    char aUnkC3[0xD0 - 0xC3];
    Shared_14050E050* pShared;              // 0xD0
};


void sub_000000014050E050(Object_14050E050*); // 0x000000014050E050
struct Vector_1408468E0
{
    Object_14050E050* pBegin;              // 0x00
    Object_14050E050* pEnd;                // 0x08
    Object_14050E050* pCapacity;           // 0x10
};

inline void DestroyRange_1408468E0(Object_14050E050* pFirst, Object_14050E050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014050E050(pFirst);
}
inline void Deallocate_1408468E0(Object_14050E050* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408468E0
void sub_00000001408468E0(Vector_1408468E0* pVector, Object_14050E050* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Object_14050E050*& rFirst = pVector->pBegin;
    Object_14050E050*& rLast = pVector->pEnd;
    Object_14050E050*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408468E0(rFirst, rLast);
        Deallocate_1408468E0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


