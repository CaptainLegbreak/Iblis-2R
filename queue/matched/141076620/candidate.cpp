// 0x0000000141076620: destroys and frees a held object.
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Node_1410B6680;
struct Map_1404D6EC0;
struct Table_1410B65D0;
void sub_00000001410B5220(void* pObject);   // 0x00000001410B5220
void sub_00000001410B6680(void* pTree, Node_1410B6680* pNode);   // 0x00000001410B6680
void sub_00000001410B65D0(Table_1410B65D0* pList);   // 0x00000001410B65D0
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0

struct Map_141076620
{
    char aData[0x20];

    __forceinline ~Map_141076620() { sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(this)); }
};

struct Index_141076620
{
    char aList[0x20];                                // 0x00
    Node_1410B6680* pRoot;                           // 0x20

    __forceinline ~Index_141076620()
    {
        sub_00000001410B6680(&pRoot, pRoot);
        sub_00000001410B65D0(reinterpret_cast<Table_1410B65D0*>(aList));
    }
};

struct Object_141076620
{
    Map_141076620 tMap;                              // 0x00
    Index_141076620 tIndex;                          // 0x20

    __forceinline ~Object_141076620() { sub_00000001410B5220(this); }
};

// Destroys the held object member by member and frees it with the global allocator.
// 0x0000000141076620
void sub_0000000141076620(Object_141076620** ppObject)
{
    Object_141076620* pObject = *ppObject;
    if (pObject)
    {
        pObject->~Object_141076620();
        GetAllocator()->Free(pObject);
    }
}
