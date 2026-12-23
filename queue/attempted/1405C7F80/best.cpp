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
struct AllocatorVtbl_1405D16A0
{
    void* slot0;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned __int64, unsigned __int64);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1405D16A0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TreeNode_1414EDB70
{
    TreeNode_1414EDB70* pParent;            // 0x00
    TreeNode_1414EDB70* pLeft;              // 0x08
    TreeNode_1414EDB70* pRight;             // 0x10
};

struct Tree_14057F7B0;
void sub_000000014057F7B0(Tree_14057F7B0* pTree);   // 0x000000014057F7B0
TreeNode_1414EDB70* sub_00000001405D16A0(Tree_14057F7B0* pTree, TreeNode_1414EDB70* pSource, Tree_14057F7B0* pParent);   // 0x00000001405D16A0

struct Tree_14057F7B0
{
    TreeNode_1414EDB70* pRoot;              // 0x00
    TreeNode_1414EDB70* pFirst;             // 0x08
    TreeNode_1414EDB70* pLast;              // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nSize;               // 0x20

    static TreeNode_1414EDB70* Minimum(TreeNode_1414EDB70* pNode)
    {
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    static TreeNode_1414EDB70* Maximum(TreeNode_1414EDB70* pNode)
    {
        while (pNode->pRight)
            pNode = pNode->pRight;
        return pNode;
    }

    __forceinline Tree_14057F7B0(const Tree_14057F7B0& tOther)
    {
            int o_nOnce0 = 1; int& nOnce = o_nOnce0; for (; nOnce; --nOnce) {}
        pFirst = (TreeNode_1414EDB70*)this;
        pRoot = nullptr;
        pLast = (TreeNode_1414EDB70*)this;
        nColor = 0;
        nSize = 0;
        if (this != &tOther)
        {
            sub_000000014057F7B0(this);
            if (tOther.pRoot)
            {
                pRoot = sub_00000001405D16A0(this, tOther.pRoot, ArgCopy_E(this));
                pFirst = Minimum(pRoot);
                pLast = Maximum(pRoot);
                nSize = tOther.nSize;
            }
        }
    }
};

struct IntArray_1405C7F80
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says the storage is not owned
    int aBuffer[8];                         // 0x18

    __forceinline IntArray_1405C7F80(const IntArray_1405C7F80& tOther)
        : pData(aBuffer), nSize(0), nCapacity(8 | 0x8000000000000000ull)
    {
        const int* pBegin = tOther.pData;
        struct W_pEnd_1 { int* v; }; W_pEnd_1 w_pEnd; w_pEnd.v = tOther.pData + tOther.nSize;
        unsigned long long nCount; nCount = w_pEnd.v - pBegin;
        if (nCount)
        {
            if (nCount > 8)
            {
                struct W_pAllocator_2 { IAllocator_415AEB00* v; }; W_pAllocator_2 w_pAllocator; w_pAllocator.v = sub_0000000140BB4BD0(); IAllocator_415AEB00*& pAllocator = w_pAllocator.v;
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

struct Key_1405C7F80
{
    int a[3];
};

struct Pair_1405C7F80
{
    float a[2];
};

struct Entry_1405C7F80
{
    Key_1405C7F80 tKey;                     // 0x00
    Tree_14057F7B0 tTree;                   // 0x10
    IntArray_1405C7F80 tValues;             // 0x38
    bool bFlag;                             // 0x70
    int nValue;                             // 0x74
    Pair_1405C7F80 tPair;                   // 0x78
    int nCount;                             // 0x80

    __forceinline Entry_1405C7F80(const Entry_1405C7F80& tOther)
        : tKey(tOther.tKey), tTree(tOther.tTree), tValues(tOther.tValues), bFlag(tOther.bFlag),
          nValue(tOther.nValue), tPair(tOther.tPair), nCount(tOther.nCount)
    {
    }
};

struct Allocator_1405C7F80
{
    void Construct(Entry_1405C7F80* pEntry, const Entry_1405C7F80& tSource);
};

// 0x00000001405C7F80
void Allocator_1405C7F80::Construct(Entry_1405C7F80* pEntry, const Entry_1405C7F80& tSource)
{
    pEntry->Entry_1405C7F80::Entry_1405C7F80(tSource);
}
