// Scalar deleting destructor: destroys the map at 0x28, frees the owned buffer at 0x10, falls back to the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern const char g_00000001417743D0[];   // 0x00000001417743D0

struct Object_1413735E0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    void* pData;                            // 0x10
    unsigned long long nSize;               // 0x18
    long long nCapacity;                    // 0x20  negative: storage not owned
    char aMap[0x20];                        // 0x28  Map_140545710
};

// 0x00000001413735E0
Object_1413735E0* sub_00000001413735E0(Object_1413735E0* pObject, unsigned int nFlags)
{
    sub_0000000140545710(reinterpret_cast<Map_140545710*>(pObject->aMap));
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->pData = nullptr;
    }
    pObject->pVtbl = g_00000001417743D0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    return pObject;
}
