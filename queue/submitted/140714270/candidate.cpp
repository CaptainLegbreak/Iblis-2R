struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

// A growable array of 4-byte items; a negative capacity marks storage it must give back.
struct IntArray_1406FD840
{
    int* pData;                             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
};
void sub_00000001406FD840(IntArray_1406FD840* pThis);   // 0x00000001406FD840

struct Value
{
    long long nValue;
};
// The pairs that a step found, 8 bytes each.
struct PairArray_140714270
{
    Value* pData;                           // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C

    void Resize(int nNew)
    {
        nSize = nNew;
        if (nCapacity < nNew)
        {
            FreeHook_1406FD790 const pfnFree = g_0000000141E09438;
            void* const pOld = pData;
            nCapacity = nNew;
            if (pfnFree)
                pfnFree(pOld);
            else
                sub_0000000140B3AC60()->Free(pOld);
            pData = static_cast<Value*>(AllocMemory_1406FD840(nCapacity * (int)sizeof(Value)));
        }
    }
};
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
struct EmptyBox_1406F6C90
{
    __m128 vMin;
    __m128 vMax;
};
extern const __m128 g_0000000141577F70;         // 0x0000000141577F70
extern EmptyBox_1406F6C90 g_0000000141CF23D0;   // 0x0000000141CF23D0
struct TreeNode_140714270
{
    EmptyBox_1406F6C90 tBox;                // 0x00
    char pad20[0x20];
};
struct Tree_140714270
{
    TreeNode_140714270* pNodes;             // 0x00
    int nNodes;                             // 0x08
    char pad0C[0x1C];

    const EmptyBox_1406F6C90* GetBox(int nNode) const
    {
        if (nNode < 0 || nNodes <= nNode)
        {
            g_0000000141CF23D0.vMin = g_0000000141577F70;
            g_0000000141CF23D0.vMax = g_0000000141577F70;
            return &g_0000000141CF23D0;
        }
        return &pNodes[nNode].tBox;
    }
};
struct BroadPhase_140714270
{
    IntArray_1406FD840 tMoved;              // 0x00
    PairArray_140714270 tPairs;             // 0x10
    int nProxy;                             // 0x20
    int nMostMoved;                         // 0x24
    int nMostPairs;                         // 0x28
    char pad2C[4];
    Tree_140714270 aTrees[4];               // 0x30
};

void sub_0000000140714460(Tree_140714270* pTree, BroadPhase_140714270* pPhase, const EmptyBox_1406F6C90* pBox);   // 0x0000000140714460
bool sub_0000000140713D60(const long long& nLeft, const long long& nRight);   // 0x0000000140713D60
struct Less
{
    bool (*pfnLess)(const long long& nLeft, const long long& nRight);   // 0x00
};
void sub_0000000140714760(Value* pFirst, Value* pLast, long long nDepth, Less tLess);   // 0x0000000140714760
extern int g_0000000141CF1CE0;   // 0x0000000141CF1CE0
extern int g_0000000141C817A4;   // 0x0000000141C817A4
extern int g_0000000141CEDAFC;   // 0x0000000141CEDAFC

inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }

// Finds the new pairs of the proxies that moved, and puts them in order.
// 0x0000000140714270
void sub_0000000140714270(BroadPhase_140714270* pPhase)
{
    pPhase->tPairs.Resize(0);
    const int nCount = pPhase->tMoved.nSize;
    ++g_0000000141CF1CE0;
    g_0000000141C817A4 = Max(g_0000000141C817A4, nCount);
    const int nMoved = pPhase->tMoved.nSize;
    g_0000000141CEDAFC += nMoved;
    pPhase->nMostMoved = Max(pPhase->nMostMoved, nMoved);
    for (int i = 0; i < nMoved; ++i)
    {
        pPhase->nProxy = pPhase->tMoved.pData[i];
        if (pPhase->nProxy == -1)
            continue;
        const int nNode = pPhase->nProxy >> 2;
        const int nTree = pPhase->nProxy & 3;
        const EmptyBox_1406F6C90* const pBox = pPhase->aTrees[nTree].GetBox(nNode);
        switch (nTree)
        {
        case 2:
        case 3:
            sub_0000000140714460(&pPhase->aTrees[2], pPhase, pBox);
            sub_0000000140714460(&pPhase->aTrees[1], pPhase, pBox);
            sub_0000000140714460(&pPhase->aTrees[0], pPhase, pBox);
            sub_0000000140714460(&pPhase->aTrees[3], pPhase, pBox);
            break;
        case 1:
            sub_0000000140714460(&pPhase->aTrees[2], pPhase, pBox);
            sub_0000000140714460(&pPhase->aTrees[3], pPhase, pBox);
            break;
        }
    }
    sub_00000001406FD840(&pPhase->tMoved);
    const int nPairs = pPhase->tPairs.nSize;
    Value* const pPairs = pPhase->tPairs.pData;
    sub_0000000140714760(pPairs, pPairs + nPairs, nPairs, { sub_0000000140713D60 });
    pPhase->nMostPairs = Max(pPhase->nMostPairs, nPairs);
}
