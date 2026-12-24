struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Lock_1409AC740
{
    _RTL_CRITICAL_SECTION* pSection;
    Lock_1409AC740(_RTL_CRITICAL_SECTION* p) : pSection(p) { if (pSection) EnterCriticalSection(pSection); }
    ~Lock_1409AC740() { if (pSection) LeaveCriticalSection(pSection); }
};

struct Link_1409AC740
{
    Link_1409AC740* pNext;          // 0x00
    Link_1409AC740* pPrev;          // 0x08
};

struct Block_1409AC740
{
    int nKind;                      // 0x00
    char _unk0x04[0xC];
    unsigned long long nSize;       // 0x10
    char _unk0x18[0x18];
    Link_1409AC740* pNext;          // 0x30
    Link_1409AC740* pPrev;          // 0x38
};

struct Pool_1409AC740
{
    char _unk0x000[0x110];
    int nFreeBlocks;                // 0x110
    int nOtherBlocks;               // 0x114
    unsigned long long nFreeBytes;  // 0x118
    _RTL_CRITICAL_SECTION tLock;    // 0x120
};

// 0x00000001409AC740
void sub_00000001409AC740(Pool_1409AC740* pPool, Block_1409AC740* pBlock)
{
    Lock_1409AC740 tGuard(&pPool->tLock);
    pBlock->pPrev->pNext = pBlock->pNext;
    pBlock->pNext->pPrev = pBlock->pPrev;
    if (pBlock->nKind == 0)
    {
        --pPool->nFreeBlocks;
        pPool->nFreeBytes -= pBlock->nSize;
    }
    else
    {
        --pPool->nOtherBlocks;
    }
}
