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
struct Shared_14057CA60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnk08;
    long nRefCount;                         // 0x0C
};

struct Buffer_14057CA60
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_14057CA60
{
    void* pVtbl;                            // 0x00
    Buffer_14057CA60 tFirst;                // 0x08
    char aUnk20[0x68 - 0x20];
    Buffer_14057CA60 tSecond;               // 0x68
    char aUnk80[0xC2 - 0x80];
    bool bActive;                           // 0xC2
    char aUnkC3[0xD0 - 0xC3];
    Shared_14057CA60* pShared;              // 0xD0
};


void sub_000000014057CA60(Object_14057CA60*); // 0x000000014057CA60
struct Vector_1408B7DE0
{
    Object_14057CA60* pBegin;              // 0x00
    Object_14057CA60* pEnd;                // 0x08
    Object_14057CA60* pCapacity;           // 0x10
};

inline void DestroyRange_1408B7DE0(Object_14057CA60* pFirst, Object_14057CA60* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057CA60(pFirst);
}
inline void Deallocate_1408B7DE0(Object_14057CA60* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}

// Destroys and frees the current elements, then adopts pNew with nSize elements and room for nCapacity
// (std::vector::_Change_array).
// 0x00000001408B7DE0
void sub_00000001408B7DE0(Vector_1408B7DE0* pVector, Object_14057CA60* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Object_14057CA60*& rFirst = pVector->pBegin;
    Object_14057CA60*& rLast = pVector->pEnd;
    Object_14057CA60*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1408B7DE0(rFirst, rLast);
        Deallocate_1408B7DE0(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}


