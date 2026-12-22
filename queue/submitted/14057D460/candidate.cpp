// iblis: std:c++17
#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
#include <type_traits>
// Move constructor: copies the leading values, takes the other's tree by swapping with an empty one, moves the small
// array (8 inline slots) and copies the trailing values.
struct TreeNode_14057D460
{
    TreeNode_14057D460* pParent; // 0x00
    TreeNode_14057D460* pLeft;   // 0x08
    TreeNode_14057D460* pRight;  // 0x10
    char nColor;                 // 0x18
};

// A red-black tree whose anchor node lives inside it.
struct Tree_14057D460
{
    TreeNode_14057D460 tAnchor; // 0x00
    unsigned long long nSize;   // 0x20

    Tree_14057D460()
    {
        tAnchor.pLeft = &tAnchor;
        nSize = 0;
        // non-original: a volatile store, which keeps its place and its register
        *(std::remove_reference_t<decltype((tAnchor.pParent))> volatile*)&tAnchor.pParent = nullptr;
        // non-original: a volatile store, which keeps its place and its register
        *(std::remove_reference_t<decltype((tAnchor.nColor))> volatile*)&tAnchor.nColor = 0;
        tAnchor.pRight = &tAnchor;
    }
    void Swap(Tree_14057D460& tOther)
    {
        TreeNode_14057D460 tTemp = tAnchor;
        tAnchor = tOther.tAnchor;
        tOther.tAnchor = tTemp;
        unsigned long long n = nSize;
        nSize = tOther.nSize;
        tOther.nSize = n; // zero when called from the move constructor
        if (nSize == 0)
        {
            tAnchor.pRight = &tAnchor;
            tAnchor.pLeft = &tAnchor;
        }
        else
            tAnchor.pParent->pParent = &tAnchor;
        if (tOther.nSize == 0)
        {
            tOther.tAnchor.pRight = &tOther.tAnchor;
            tOther.tAnchor.pLeft = &tOther.tAnchor;
        }
        else
            tOther.tAnchor.pParent->pParent = &tOther.tAnchor;
    }
    Tree_14057D460(Tree_14057D460&& tOther)
        : Tree_14057D460()
    {
        TreeNode_14057D460 tTemp = tAnchor;
        tAnchor = tOther.tAnchor;
        tOther.tAnchor = tTemp;
        nSize = Get_L(tOther.nSize);
        tOther.nSize = 0;
        if (nSize == 0)
        {
            tAnchor.pRight = &tAnchor;
            tAnchor.pLeft = &tAnchor;
        }
        else
            tAnchor.pParent->pParent = &tAnchor;
        tOther.tAnchor.pRight = &tOther.tAnchor;
        tOther.tAnchor.pLeft = &tOther.tAnchor;
    }
};

// An array that keeps up to 8 elements inside itself.
struct SmallArray_14057D460
{
    void* pData;                       // 0x00
    unsigned long long nSize;          // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bNotOwned : 1;
    unsigned int aInline[8]; // 0x18

    SmallArray_14057D460()
        : pData(aInline), nSize(0), nCapacity(8), bNotOwned(1)
    {
    }
    SmallArray_14057D460(SmallArray_14057D460&& tOther)
        : SmallArray_14057D460()
    {
        Assign(&tOther);
    }
    void Assign(SmallArray_14057D460* pOther); // 0x000000014024D5D0
};

struct Pair_14057D460
{
    float x;
    float y;
};

struct Value_14057D460
{
    Pair_14057D460 d00;          // 0x00
    int n08;                     // 0x08
    Tree_14057D460 tTree;        // 0x10
    SmallArray_14057D460 tArray; // 0x38
    bool b70;                    // 0x70
    int n74;                     // 0x74
    Pair_14057D460 d78;          // 0x78
    int n80;                     // 0x80

    Value_14057D460(Value_14057D460&& o);
};

// 0x000000014057D460
Value_14057D460::Value_14057D460(Value_14057D460&& o)
    : d00(o.d00), n08(o.n08), tTree(static_cast<Tree_14057D460&&>(o.tTree)),
      tArray(static_cast<SmallArray_14057D460&&>(o.tArray)), b70(o.b70), n74(o.n74), d78(o.d78), n80(o.n80)
{
}
