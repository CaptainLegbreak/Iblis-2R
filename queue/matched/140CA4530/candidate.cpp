#include <cstring>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A pool of equal blocks; its lock follows it in the object.
struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000

extern sub_0000000140BC7BB0_Object g_0000000141EAAF40;   // 0x0000000141EAAF40
extern _RTL_SRWLOCK g_0000000141EAAFD8;   // 0x0000000141EAAFD8
extern sub_0000000140BC7BB0_Object g_0000000141EAAEA0;   // 0x0000000141EAAEA0
extern _RTL_SRWLOCK g_0000000141EAAF38;   // 0x0000000141EAAF38
extern sub_0000000140BC7BB0_Object g_0000000141EAAE00;   // 0x0000000141EAAE00
extern _RTL_SRWLOCK g_0000000141EAAE98;   // 0x0000000141EAAE98

inline void* PoolAllocate(sub_0000000140BC7BB0_Object* pPool, _RTL_SRWLOCK* pLock)
{
    AcquireSRWLockExclusive(pLock);
    void* pMemory = sub_0000000140BC8000(pPool);
    ReleaseSRWLockExclusive(pLock);
    return pMemory;
}

struct D2TileLibraryEntryStrc
{
    char unk0x00[0x14];
    int nOrientation;                   // 0x14
    int nIndex;                         // 0x18
    int nSubIndex;                      // 0x1C
    char unk0x20[0x58];
};

struct D2FindTileNodeStrc
{
    D2TileLibraryEntryStrc* pTile;      // 0x00
    D2FindTileNodeStrc* pNext;          // 0x08
};

struct D2FindTileEntryStrc
{
    int nKey2;                          // 0x00
    int nKey3;                          // 0x04
    int nKey1;                          // 0x08
    D2FindTileNodeStrc* pTileList;      // 0x10
    D2FindTileEntryStrc* pNext;         // 0x18
};

struct D2TileLibraryHashStrc
{
    D2FindTileEntryStrc* pNodes[0x80];
};

struct D2TileProject_140CA4530
{
    char unk0x000[0x10C];
    int nTiles;                         // 0x10C
    D2TileLibraryEntryStrc* pTiles;     // 0x110
};

inline unsigned char FindTileHash(int nSubIndex, int nIndex, int nOrientation)
{
    return (2 * nSubIndex - nOrientation + nIndex) & 0x7F;
}

inline D2FindTileNodeStrc* FindTileCreateNode(D2TileLibraryEntryStrc* pTile)
{
    D2FindTileNodeStrc* pNode = static_cast<D2FindTileNodeStrc*>(PoolAllocate(&g_0000000141EAAE00, &g_0000000141EAAE98));
    pNode->pNext = nullptr;
    pNode->pTile = pTile;
    return pNode;
}

inline void FindTileAddToEntry(D2FindTileEntryStrc* pEntry, D2TileLibraryEntryStrc* pTile)
{
    for (D2FindTileNodeStrc* pNode = pEntry->pTileList; pNode; pNode = pNode->pNext)
    {
        if (pNode->pTile == pTile)
            return;
    }
    D2FindTileNodeStrc* pNode = FindTileCreateNode(pTile);
    pNode->pNext = pEntry->pTileList;
    pEntry->pTileList = pNode;
}

inline void FindTileAddEntry(D2FindTileEntryStrc** ppBucket, D2TileLibraryEntryStrc* pTile)
{
    D2FindTileEntryStrc* pEntry = static_cast<D2FindTileEntryStrc*>(PoolAllocate(&g_0000000141EAAEA0, &g_0000000141EAAF38));
    memset(pEntry, 0, sizeof(D2FindTileEntryStrc));
    pEntry->nKey3 = pTile->nSubIndex;
    pEntry->nKey2 = pTile->nIndex;
    pEntry->nKey1 = pTile->nOrientation;
    pEntry->pNext = *ppBucket;
    *ppBucket = pEntry;
    pEntry->pTileList = FindTileCreateNode(pTile);
}

inline D2TileLibraryHashStrc* FindTileCreateTable()
{
    D2TileLibraryHashStrc* pHash = static_cast<D2TileLibraryHashStrc*>(PoolAllocate(&g_0000000141EAAF40, &g_0000000141EAAFD8));
    memset(pHash, 0, sizeof(D2TileLibraryHashStrc));
    return pHash;
}

inline void FindTileAddTile(D2TileLibraryHashStrc* pHash, D2TileLibraryEntryStrc* pTile)
{
    int bNew = 1;
    D2FindTileEntryStrc** ppBucket = &pHash->pNodes[FindTileHash(pTile->nSubIndex, pTile->nIndex, pTile->nOrientation)];
    D2FindTileEntryStrc* pEntry = *ppBucket;
    while (pEntry && bNew)
    {
        if (pEntry->nKey3 == pTile->nSubIndex && pEntry->nKey2 == pTile->nIndex && pEntry->nKey1 == pTile->nOrientation)
            bNew = 0;
        else
            pEntry = pEntry->pNext;
    }
    if (bNew)
        FindTileAddEntry(ppBucket, pTile);
    else
        FindTileAddToEntry(pEntry, pTile);
}

// Builds a tile library's lookup table: its tiles by orientation, index and sub index.
// 0x0000000140CA4530
D2TileLibraryHashStrc* sub_0000000140CA4530(D2TileProject_140CA4530* pLibrary)
{
    D2TileLibraryHashStrc* pHash = FindTileCreateTable();
    for (int i = 0; i < pLibrary->nTiles; ++i)
        FindTileAddTile(pHash, &pLibrary->pTiles[i]);
    return pHash;
}
