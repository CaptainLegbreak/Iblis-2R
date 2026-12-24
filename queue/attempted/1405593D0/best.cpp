// iblis: std:c++17
// Copy-constructs an entry in place: a 12-byte key, an ordered tree (cloned node by node), a small array of
// ints that keeps up to eight in place, then a flag, a value, a pair and a count.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct IAllocator_415AEB00;
struct AllocatorVtbl_140562AF0
{
    void* slot0;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned __int64, unsigned __int64);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140562AF0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TreeNode_14145F540
{
    TreeNode_14145F540* pParent;            // 0x00
    TreeNode_14145F540* pLeft;              // 0x08
    TreeNode_14145F540* pRight;             // 0x10
};

struct Tree_140510DA0;
void sub_0000000140510DA0(Tree_140510DA0* pTree);   // 0x0000000140510DA0
TreeNode_14145F540* sub_0000000140562AF0(Tree_140510DA0* pTree, TreeNode_14145F540* pSource, Tree_140510DA0* pParent);   // 0x0000000140562AF0

struct Tree_140510DA0
{
    TreeNode_14145F540* pRoot;              // 0x00
    TreeNode_14145F540* pFirst;             // 0x08
    TreeNode_14145F540* pLast;              // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nSize;               // 0x20

    static TreeNode_14145F540* Minimum(TreeNode_14145F540* pNode)
    {
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    static TreeNode_14145F540* Maximum(TreeNode_14145F540* pNode)
    {
        while (pNode->pRight)
            pNode = pNode->pRight;
        return pNode;
    }

    __forceinline Tree_140510DA0(const Tree_140510DA0& tOther)
    {
            int o_nOnce0 = 1; int& nOnce = o_nOnce0; for (; nOnce; --nOnce) {}
        pFirst = (TreeNode_14145F540*)this;
        pRoot = nullptr;
        pLast = (TreeNode_14145F540*)this;
        nColor = 0;
        nSize = 0;
        if (this != &tOther)
        {
            sub_0000000140510DA0(this);
            if (tOther.pRoot)
            {
                pRoot = sub_0000000140562AF0(this, tOther.pRoot, ArgCopy_E(this));
                pFirst = Minimum(pRoot);
                pLast = Maximum(pRoot);
                nSize = tOther.nSize;
            }
        }
    }
};

struct IntArray_1405593D0
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says the storage is not owned
    int aBuffer[8];                         // 0x18

    __forceinline IntArray_1405593D0(const IntArray_1405593D0& tOther)
        : pData(aBuffer), nSize(0), nCapacity(8 | 0x8000000000000000ull)
    {
        const int* pBegin = tOther.pData;
        struct W_pEnd_1 { int* v; }; W_pEnd_1 w_pEnd; w_pEnd.v = tOther.pData + tOther.nSize;
        unsigned long long nCount; nCount = w_pEnd.v - pBegin;
        if (nCount)
        {
            if (nCount > 8)
            {
                struct W_pAllocator_2 { IAllocator_415AEB00* v; }; W_pAllocator_2 w_pAllocator; w_pAllocator.v = sub_0000000140B3AC60(); IAllocator_415AEB00*& pAllocator = w_pAllocator.v;
                void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned __int64, unsigned __int64) = pAllocator->pVtbl->Allocate;
                pData = (int*)pfnAllocate(pAllocator, nCount * 4, 0x10);
                nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            int* pDest = pData;
            for (const int* p = pBegin; p != w_pEnd.v; ++p)
                *pDest++ = *p;
            nSize = nCount;
        }
    }
};

struct Key_1405593D0
{
    int a[3];
};

struct Pair_1405593D0
{
    float a[2];
};

struct Entry_1405593D0
{
    Key_1405593D0 tKey;                     // 0x00
    Tree_140510DA0 tTree;                   // 0x10
    IntArray_1405593D0 tValues;             // 0x38
    bool bFlag;                             // 0x70
    int nValue;                             // 0x74
    Pair_1405593D0 tPair;                   // 0x78
    int nCount;                             // 0x80

    __forceinline Entry_1405593D0(const Entry_1405593D0& tOther)
        : tKey(tOther.tKey), tTree(tOther.tTree), tValues(tOther.tValues), bFlag(tOther.bFlag),
          nValue(tOther.nValue), tPair(tOther.tPair), nCount(tOther.nCount)
    {
    }
};

struct Allocator_1405593D0
{
    void Construct(Entry_1405593D0* pEntry, const Entry_1405593D0& tSource);
};

// 0x00000001405593D0
void Allocator_1405593D0::Construct(Entry_1405593D0* pEntry, const Entry_1405593D0& tSource)
{
    pEntry->Entry_1405593D0::Entry_1405593D0(tSource);
}
