// 0x00000001410FA9C0: destroys and frees a held object.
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Tree_1410FA9C0
{
    void* pHead;                                     // +0x00
};

struct Object_1410FA9C0
{
    char aUnk00[0x20];
    char aList[0x20];                                // +0x20
    Tree_1410FA9C0 tTree;                            // +0x40
};

void sub_0000000141139860(Object_1410FA9C0* pObject);   // 0x0000000141139860
void sub_000000014113ACC0(Tree_1410FA9C0* pTree, void* pHead);   // 0x000000014113ACC0
void sub_000000014113AC10(void* pList);   // 0x000000014113AC10
void sub_0000000140545710(Object_1410FA9C0* pObject);   // 0x0000000140545710

// Destroys the held object member by member and frees it with the global allocator.
// 0x00000001410FA9C0
void sub_00000001410FA9C0(Object_1410FA9C0** ppObject)
{
    Object_1410FA9C0* pObject = *ppObject;
    if (pObject)
    {
        sub_0000000141139860(pObject);
        sub_000000014113ACC0(&pObject->tTree, pObject->tTree.pHead);
        sub_000000014113AC10(pObject->aList);
        sub_0000000140545710(pObject);
        GetAllocator()->Free(pObject);
    }
}
