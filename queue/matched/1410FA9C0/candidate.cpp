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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Node_14113ACC0;
struct Map_140545710;
struct Table_14113AC10;
void sub_0000000141139860(void* pObject);   // 0x0000000141139860
void sub_000000014113ACC0(void* pTree, Node_14113ACC0* pNode);   // 0x000000014113ACC0
void sub_000000014113AC10(Table_14113AC10* pList);   // 0x000000014113AC10
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710

struct Map_1410FA9C0
{
    char aData[0x20];

    __forceinline ~Map_1410FA9C0() { sub_0000000140545710(reinterpret_cast<Map_140545710*>(this)); }
};

struct Index_1410FA9C0
{
    char aList[0x20];                                // 0x00
    Node_14113ACC0* pRoot;                           // 0x20

    __forceinline ~Index_1410FA9C0()
    {
        sub_000000014113ACC0(&pRoot, pRoot);
        sub_000000014113AC10(reinterpret_cast<Table_14113AC10*>(aList));
    }
};

struct Object_1410FA9C0
{
    Map_1410FA9C0 tMap;                              // 0x00
    Index_1410FA9C0 tIndex;                          // 0x20

    __forceinline ~Object_1410FA9C0() { sub_0000000141139860(this); }
};

// Destroys the held object member by member and frees it with the global allocator.
// 0x00000001410FA9C0
void sub_00000001410FA9C0(Object_1410FA9C0** ppObject)
{
    Object_1410FA9C0* pObject = *ppObject;
    if (pObject)
    {
        pObject->~Object_1410FA9C0();
        GetAllocator()->Free(pObject);
    }
}
