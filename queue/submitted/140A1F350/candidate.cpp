struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Lock_140A1F350
{
    _RTL_CRITICAL_SECTION* pSection;
    Lock_140A1F350(_RTL_CRITICAL_SECTION* p) : pSection(p) { if (pSection) EnterCriticalSection(pSection); }
    ~Lock_140A1F350() { if (pSection) LeaveCriticalSection(pSection); }
};

struct Link_140A1F350
{
    Link_140A1F350* pNext;          // 0x00
    Link_140A1F350* pPrev;          // 0x08
};

struct Block_140A1F350
{
    int nKind;                      // 0x00
    char _unk0x04[0xC];
    unsigned long long nSize;       // 0x10
    char _unk0x18[0x18];
    Link_140A1F350* pNext;          // 0x30
    Link_140A1F350* pPrev;          // 0x38
};

struct Pool_140A1F350
{
    char _unk0x000[0x110];
    int nFreeBlocks;                // 0x110
    int nOtherBlocks;               // 0x114
    unsigned long long nFreeBytes;  // 0x118
    _RTL_CRITICAL_SECTION tLock;    // 0x120
};

// 0x0000000140A1F350
void sub_0000000140A1F350(Pool_140A1F350* pPool, Block_140A1F350* pBlock)
{
    Lock_140A1F350 tGuard(&pPool->tLock);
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
