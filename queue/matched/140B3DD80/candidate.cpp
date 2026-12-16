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

struct ListNode_0000000140B3DD80
{
    ListNode_0000000140B3DD80* pNext;
    ListNode_0000000140B3DD80* pPrev;
};

struct Object_0000000140B3DD80
{
    const void* pVtbl;
    unsigned char aData[0x50];
    ListNode_0000000140B3DD80 tNode;   // 0x58
};
extern const char g_0000000141777478[];   // 0x0000000141777478

// Scalar deleting destructor: unlinks the object from its list, sets the base vtable, then frees when bit 0 is set.
// 0x0000000140B3DD80
Object_0000000140B3DD80* sub_0000000140B3DD80(Object_0000000140B3DD80* pObject, unsigned int nFlags)
{
    ListNode_0000000140B3DD80* pNode = &pObject->tNode;
    pNode->pPrev->pNext = pNode->pNext;
    pNode->pNext->pPrev = pNode->pPrev;
    pObject->pVtbl = g_0000000141777478;
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
