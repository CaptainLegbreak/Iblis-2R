// iblis: tls:exe
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140B3AB00
    void Slot2() override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};
extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The recorded body of 0x140B3AC60, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
    return s_pAllocator;
}

typedef void (*Release_140C25470)(void* pData);
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct sub_0000000140B4D810_Object;
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141DBBA40;   // 0x0000000141DBBA40
extern _RTL_SRWLOCK g_0000000141DBBAD8;   // 0x0000000141DBBAD8
extern sub_0000000140B4D810_Object g_0000000141DBBAE0;   // 0x0000000141DBBAE0
extern _RTL_SRWLOCK g_0000000141DBBB78;   // 0x0000000141DBBB78
extern sub_0000000140B4D810_Object g_0000000141DBBB80;   // 0x0000000141DBBB80
extern _RTL_SRWLOCK g_0000000141DBBC18;   // 0x0000000141DBBC18

__forceinline void PoolFree(sub_0000000140B4D810_Object* pPool, _RTL_SRWLOCK* pLock, void* pObject)
{
    AcquireSRWLockExclusive(pLock);
    sub_0000000140B4DDE0(pPool, static_cast<char*>(pObject));
    ReleaseSRWLockExclusive(pLock);
}

struct D2TileRefStrc
{
    void* pTile;                            // 0x00
    D2TileRefStrc* pNext;                   // 0x08
};
struct D2TileHashNodeStrc
{
    char pad00[0x10];
    D2TileRefStrc* pRefs;                   // 0x10
    D2TileHashNodeStrc* pNext;              // 0x18
};
struct D2TileLibraryHeaderStrc;
struct D2TileLibraryHashStrc
{
    char pad000[0x108];
    D2TileLibraryHeaderStrc* pLibrary;      // 0x108
    D2TileHashNodeStrc** ppTable;           // 0x110
    D2TileLibraryHashStrc* pNext;           // 0x118
};
extern D2TileLibraryHashStrc* g_0000000141E69C88;   // 0x0000000141E69C88
void sub_0000000140C28270(D2TileLibraryHeaderStrc* pLibrary);   // 0x0000000140C28270

inline void FreeTable(D2TileHashNodeStrc** ppTable)
{
    for (int i = 0; i < 128; ++i)
    {
        for (D2TileHashNodeStrc* pNode = ppTable[i]; pNode;)
        {
            D2TileRefStrc* pRef = pNode->pRefs;
            D2TileHashNodeStrc* pNext = pNode->pNext;
            while (pRef)
            {
                D2TileRefStrc* pNextRef = pRef->pNext;
                PoolFree(&g_0000000141DBBA40, &g_0000000141DBBAD8, pRef);
                pRef = pNextRef;
            }
            pNode->pRefs = nullptr;
            PoolFree(&g_0000000141DBBAE0, &g_0000000141DBBB78, pNode);
            pNode = pNext;
        }
        ppTable[i] = nullptr;
    }
    PoolFree(&g_0000000141DBBB80, &g_0000000141DBBC18, ppTable);
}

// Frees every loaded tile library with its hash table of tiles.
// 0x0000000140C25670
void sub_0000000140C25670()
{
    for (D2TileLibraryHashStrc* p = g_0000000141E69C88; p;)
    {
        D2TileLibraryHashStrc* pNext = p->pNext;
        sub_0000000140C28270(p->pLibrary);
        p->pLibrary = nullptr;
        if (p->ppTable)
            FreeTable(p->ppTable);
        p->ppTable = nullptr;
        GetAllocator()->Free(p);
        p = pNext;
    }
    g_0000000141E69C88 = nullptr;
}
