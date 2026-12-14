struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_140144890;
void sub_0000000140144890(Shared_140144890** ppElement);   // 0x0000000140144890

struct OwnedTree_1408F6140
{
    char aTree[0x30];
    ~OwnedTree_1408F6140() { sub_0000000140144890(reinterpret_cast<Shared_140144890**>(aTree)); }
};

struct Buffer_1408F6140
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (negative: borrowed)
    ~Buffer_1408F6140()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct Object_1408F6140
{
    void* pVtbl;                            // 0x00
    Buffer_1408F6140 buffer;                // 0x08
    char unk0x20[0xA0];
    OwnedTree_1408F6140 tree;               // 0xC0
};

// Scalar deleting destructor: releases the element list, frees the owned buffer unless it is borrowed, then frees the object.
// 0x00000001408F6140
Object_1408F6140* sub_00000001408F6140(Object_1408F6140* pObject, unsigned int nFlags)
{
    pObject->~Object_1408F6140();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
            pAllocator->Free(pObject);
    }
    return pObject;
}
