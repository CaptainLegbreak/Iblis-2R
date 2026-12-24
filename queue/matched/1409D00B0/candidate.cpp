// 0x00000001409D00B0  destroys and frees a node that owns two arrays of object pointers: releases every object in
// both arrays, frees each array's storage through the process allocator when it owns it (capacity not negative),
// then returns the node to the owner's allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1409D00B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct PointerArray_1409D00B0
{
    Object_1409D00B0** pData;           // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10 (negative when the storage is not owned)

    ~PointerArray_1409D00B0()
    {
        if (nCapacity >= 0)
        {
            Object_1409D00B0** pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Node_1409D00B0
{
    void* pUnk00;                       // 0x00
    PointerArray_1409D00B0 tSecond;     // 0x08
    PointerArray_1409D00B0 tFirst;      // 0x20

    void ReleaseAll()
    {
        for (Object_1409D00B0** p = tFirst.pData, **pEnd = tFirst.pData + tFirst.nSize; p != pEnd; ++p)
        {
            if (*p)
                (*p)->Release();
        }
        for (Object_1409D00B0** p = tSecond.pData, **pEnd = tSecond.pData + tSecond.nSize; p != pEnd; ++p)
        {
            if (*p)
                (*p)->Release();
        }
    }
};

struct Owner_1409D00B0
{
    char aUnk00[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x10
};

// 0x00000001409D00B0
void sub_00000001409D00B0(Owner_1409D00B0* pThis, Node_1409D00B0* pNode)
{
    if (pNode)
    {
        pNode->ReleaseAll();
        IAllocator_415AEB00* pAllocator = pThis->pAllocator;
        pNode->~Node_1409D00B0();
        pAllocator->Free(pNode);
    }
}
