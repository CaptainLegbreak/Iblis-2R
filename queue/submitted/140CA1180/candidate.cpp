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
struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};
extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The recorded body of 0x140BB4BD0, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}

typedef void (*Release_140CA0F80)(void* pData);
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141EAAE00;   // 0x0000000141EAAE00
extern _RTL_SRWLOCK g_0000000141EAAE98;   // 0x0000000141EAAE98
extern sub_0000000140BC7BB0_Object g_0000000141EAAEA0;   // 0x0000000141EAAEA0
extern _RTL_SRWLOCK g_0000000141EAAF38;   // 0x0000000141EAAF38
extern sub_0000000140BC7BB0_Object g_0000000141EAAF40;   // 0x0000000141EAAF40
extern _RTL_SRWLOCK g_0000000141EAAFD8;   // 0x0000000141EAAFD8

__forceinline void PoolFree(sub_0000000140BC7BB0_Object* pPool, _RTL_SRWLOCK* pLock, void* pObject)
{
    AcquireSRWLockExclusive(pLock);
    sub_0000000140BC8180(pPool, static_cast<char*>(pObject));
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
extern D2TileLibraryHashStrc* g_0000000141F58EF8;   // 0x0000000141F58EF8
void sub_0000000140CA3D80(D2TileLibraryHeaderStrc* pLibrary);   // 0x0000000140CA3D80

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
                PoolFree(&g_0000000141EAAE00, &g_0000000141EAAE98, pRef);
                pRef = pNextRef;
            }
            pNode->pRefs = nullptr;
            PoolFree(&g_0000000141EAAEA0, &g_0000000141EAAF38, pNode);
            pNode = pNext;
        }
        ppTable[i] = nullptr;
    }
    PoolFree(&g_0000000141EAAF40, &g_0000000141EAAFD8, ppTable);
}

// Frees every loaded tile library with its hash table of tiles.
// 0x0000000140CA1180
void sub_0000000140CA1180()
{
    for (D2TileLibraryHashStrc* p = g_0000000141F58EF8; p;)
    {
        D2TileLibraryHashStrc* pNext = p->pNext;
        sub_0000000140CA3D80(p->pLibrary);
        p->pLibrary = nullptr;
        if (p->ppTable)
            FreeTable(p->ppTable);
        p->ppTable = nullptr;
        GetAllocator()->Free(p);
        p = pNext;
    }
    g_0000000141F58EF8 = nullptr;
}
