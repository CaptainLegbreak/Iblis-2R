struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Object_1405B6F60;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
void sub_00000001405B6F60(Object_1405B6F60* pFirst, Object_1405B6F60* pLast);   // 0x00000001405B6F60

struct Object_1405B6F60
{
    void* pData;                    // 0x00
    char aUnk08[0x8];
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char aUnk18[0xC0 - 0x18];
    void* pHandle;                  // 0xC0
};

struct Vector_1408357D0
{
    Object_1405B6F60* pFirst;              // 0x00
    Object_1405B6F60* pLast;               // 0x08
    Object_1405B6F60* pEnd;                // 0x10
};

// Swaps in a new array: destroys and frees the old elements, then points at the new storage.
// 0x00000001408357D0
void sub_00000001408357D0(Vector_1408357D0* pThis, Object_1405B6F60* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Object_1405B6F60*& rFirst = pThis->pFirst;
    Object_1405B6F60*& rLast = pThis->pLast;
    Object_1405B6F60*& rEnd = pThis->pEnd;
    if (rFirst)
    {
        sub_00000001405B6F60(rFirst, rLast);
        void* pMemory = rFirst;
        if (pMemory)
            sub_00000001406DC3E0()->Free(pMemory);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
