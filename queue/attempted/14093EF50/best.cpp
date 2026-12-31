struct Allocator_141C1DCD0
{
    struct Table
    {
        void* pSlot0;
        void* (*Allocate)(Allocator_141C1DCD0* pThis, unsigned long long nSize, unsigned long long nAlign);
    }* pTable;
};
template <class T> struct It_ { T* p_; It_() = default; It_(T* p) : p_(p) {} T& operator*() const { return *p_; } T* operator->() const { return p_; } It_& operator++() { ++p_; return *this; } It_ operator++(int) { It_ t = *this; ++p_; return t; } It_& operator--() { --p_; return *this; } bool operator!=(const It_& x) const { return p_ != x.p_; } bool operator==(const It_& x) const { return p_ == x.p_; } bool operator<(const It_& x) const { return p_ < x.p_; } It_ operator+(long long n) const { return It_(p_ + n); } T& operator[](long long n) const { return p_[n]; } It_& operator+=(long long n) { p_ += n; return *this; } operator T*() const { return p_; } };
extern Allocator_141C1DCD0 g_0000000141C1DCD0;   // 0x0000000141C1DCD0
#include <new>

struct Rest_14093EF50
{
    char aData[0x128];
    Rest_14093EF50(const Rest_14093EF50& t);   // 0x0000000140908B00
};

struct Item_14093EF50
{
    void* p00;                              // 0x00
    Rest_14093EF50 tRest;                   // 0x08
};

inline Item_14093EF50* CopyItems(Item_14093EF50* pFirst, Item_14093EF50* pLast, Item_14093EF50* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) Item_14093EF50(*pFirst);
    return pTo;
}

// An array whose capacity's top bit marks storage it doesn't own.
struct Array_14093EF50
{
    Item_14093EF50* pData;                  // 0x00
    long long nSize;                        // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct List_14093EF50
{
    Item_14093EF50* pData;                  // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    List_14093EF50(List_14093EF50&& t) : pData(nullptr), nSize(0), nCapacity(0)
    {
        It_<Item_14093EF50> pFirst = t.pData;
        if (t.nCapacity >= 0)
        {
            pData = pFirst;
            nSize = t.nSize;
            nCapacity = t.nCapacity & 0x7FFFFFFFFFFFFFFF;
            t.nCapacity &= 0x8000000000000000;
            t.pData = nullptr;
            t.nSize = 0;
        }
        else
            Assign(pFirst, pFirst + t.nSize);
    }
    void Assign(Item_14093EF50* pFirst, Item_14093EF50* pLast)
    {
        
        struct W_nCount_0 { long long v; }; W_nCount_0 w_nCount; w_nCount.v = pLast - pFirst;
        Item_14093EF50* pNew = nullptr;
        if (w_nCount.v * sizeof(Item_14093EF50))
            pNew = (Item_14093EF50*)g_0000000141C1DCD0.pTable->Allocate(&g_0000000141C1DCD0, w_nCount.v * sizeof(Item_14093EF50), 8);
        pData = pNew;
        nCapacity = w_nCount.v & 0x7FFFFFFFFFFFFFFF;
        CopyItems(pFirst, pLast, pNew);
        nSize = w_nCount.v;
    }
};

struct Set_14093EF50
{
    List_14093EF50 tItems;                  // 0x00
    bool b18;                               // 0x18
    int n20;                                // 0x20

    Set_14093EF50(Set_14093EF50&& t);
};

// Takes the items over when the other set owns them, copies them otherwise.
// 0x000000014093EF50
Set_14093EF50::Set_14093EF50(Set_14093EF50&& t) : tItems((List_14093EF50&&)t.tItems), b18(t.b18), n20(t.n20)
{
}
