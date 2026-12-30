// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <new>
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs the allocator of the registry, by its first interface, as the other vectors here use it

struct Settings_140595770;

struct Element_140595770
{
    char aData[0x18];
};

// blz array with room for four elements inline.
struct InlineArray_140595770
{
    Element_140595770* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Element_140595770 aInline[4];               // 0x18

    InlineArray_140595770()
        : pData(aInline), nSize(0), nCapacity(4), bNotOwned(1)
    {
    }
};

struct Range_140595770
{
    InlineArray_140595770 tEntries;             // 0x00
    float fMin1 = 5.0f;                         // 0x78
    float fMax1 = 10.0f;                        // 0x7C
    float fMin2 = 5.0f;                         // 0x80
    float fMax2 = 10.0f;                        // 0x84
};

struct Flags_140595770
{
    bool bFlag = false;                         // 0x00
    int nValue = 0;                             // 0x04
    long long nUnknown;                         // 0x08
};

struct Settings_140595770
{
    Range_140595770 tRange0;                    // 0x000
    Range_140595770 tRange1;                    // 0x088
    Range_140595770 tRange2;                    // 0x110
    Range_140595770 tRange3;                    // 0x198
    int nValue220 = 0;                        // 0x220
    int nIndex = -1;                            // 0x224
    Flags_140595770 tFlags;                     // 0x228
    int nValue238 = 0;                          // 0x238
    int nValue23C = -1;                         // 0x23C
    int nValue240 = -1;                         // 0x240
    int nValue244 = 0;                          // 0x244
    void* pValue248 = nullptr;                  // 0x248
};
// 0x0000000140595770
static __declspec(noinline) void sub_0000000140595770(void* pUnused, Settings_140595770* pSettings)
{
    new (pSettings) Settings_140595770();
}
struct Object_140558FA0;
struct Record_1405619D0
{
    char data[0x88];
};
Record_1405619D0* sub_00000001405619D0(Record_1405619D0* pTo, const Record_1405619D0& tFrom);   // 0x00000001405619D0

struct Rect_140558FA0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_140558FA0
{
    Record_1405619D0 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_140558FA0 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};
// 0x0000000140558FA0
static __declspec(noinline) void sub_0000000140558FA0(void* pContext, Object_140558FA0* pThis, Object_140558FA0* pFrom)
{
    sub_00000001405619D0(&pThis->aBuffers[0], *(const Record_1405619D0*)(&pFrom->aBuffers[0]));
    sub_00000001405619D0(&pThis->aBuffers[1], *(const Record_1405619D0*)(&pFrom->aBuffers[1]));
    sub_00000001405619D0(&pThis->aBuffers[2], *(const Record_1405619D0*)(&pFrom->aBuffers[2]));
    sub_00000001405619D0(&pThis->aBuffers[3], *(const Record_1405619D0*)(&pFrom->aBuffers[3]));
    pThis->n220 = pFrom->n220;
    pThis->n224 = pFrom->n224;
    pThis->tRect = pFrom->tRect;
    pThis->n238 = pFrom->n238;
    pThis->n23C = pFrom->n23C;
    pThis->n240 = pFrom->n240;
    pThis->n244 = pFrom->n244;
    pThis->p248 = pFrom->p248;
}
struct Object_14050E620
{
    void* aData[0x250 / 8];

    Object_14050E620() { sub_0000000140595770(nullptr, reinterpret_cast<Settings_140595770*>(this)); }
    Object_14050E620(const Object_14050E620& tOther) { sub_0000000140558FA0(nullptr, (Object_140558FA0*)this, (Object_140558FA0*)&tOther); }
    Object_14050E620(Object_14050E620&& tOther);   // 0x000000014050E620
};

struct Element_140506A30;
struct Vector_140562070;
struct Element_140506A30 { char aData[0x250];
 ~Element_140506A30(); // 0x000000014050E800
};


struct Vector_140562070
{
    Element_140506A30* pBegin;              // 0x00
    Element_140506A30* pEnd;                // 0x08
    Element_140506A30* pCapacity;           // 0x10
};

inline void DestroyRange_140562070(Element_140506A30* pFirst, Element_140506A30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140506A30();
}
inline void Deallocate_140562070(Element_140506A30* pMemory)
{
    if (pMemory)
        sub_000000014066C7B0()->Free(pMemory);
}
// 0x0000000140562070
static __declspec(noinline) void sub_0000000140562070(Vector_140562070* pVector, Element_140506A30* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140506A30*& rFirst = pVector->pBegin;
    Element_140506A30*& rLast = pVector->pEnd;
    Element_140506A30*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_140562070(rFirst, rLast);
        Deallocate_140562070(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_14050E620>
{
public:
    typedef Object_14050E620 value_type;
    allocator() {}
    Object_14050E620* allocate(size_t n) { return static_cast<Object_14050E620*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_14050E620), alignof(Object_14050E620))); }
    void deallocate(Object_14050E620* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_14050E620* std::vector<Object_14050E620>::_Umove(Object_14050E620* pFirst, Object_14050E620* pLast, Object_14050E620* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_14050E620>::_Umove_if_noexcept(Object_14050E620* pFirst, Object_14050E620* pLast, Object_14050E620* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Object_14050E620>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
    // non-original, no code: an empty loop; it settles how the loops behind it are laid out
    for (int nOnce = 1; nOnce; --nOnce) { }
}
template<> __forceinline void std::vector<Object_14050E620>::_Change_array(Object_14050E620* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140562070((Vector_140562070*)(this), (Element_140506A30*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_14050E620>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001405959A0
template<> template<> Object_14050E620* std::vector<Object_14050E620>::_Emplace_reallocate<>(Object_14050E620* const pWhere)
{
    Object_14050E620*& pFirst = _Mypair._Myval2._Myfirst;
    Object_14050E620*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_14050E620* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_14050E620>>::construct(_Getal(), pNew + nWhere);
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}
