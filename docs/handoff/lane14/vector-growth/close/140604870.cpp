// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <new>
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Settings_140604640;

struct Element_140604640
{
    char aData[0x18];
};

// blz array with room for four elements inline.
struct InlineArray_140604640
{
    Element_140604640* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Element_140604640 aInline[4];               // 0x18

    InlineArray_140604640()
        : pData(aInline), nSize(0), nCapacity(4), bNotOwned(1)
    {
    }
};

struct Range_140604640
{
    InlineArray_140604640 tEntries;             // 0x00
    float fMin1 = 5.0f;                         // 0x78
    float fMax1 = 10.0f;                        // 0x7C
    float fMin2 = 5.0f;                         // 0x80
    float fMax2 = 10.0f;                        // 0x84
};

struct Flags_140604640
{
    bool bFlag = false;                         // 0x00
    int nValue = 0;                             // 0x04
    long long nUnknown;                         // 0x08
};

struct Settings_140604640
{
    Range_140604640 tRange0;                    // 0x000
    Range_140604640 tRange1;                    // 0x088
    Range_140604640 tRange2;                    // 0x110
    Range_140604640 tRange3;                    // 0x198
    int nValue220 = 0;                        // 0x220
    int nIndex = -1;                            // 0x224
    Flags_140604640 tFlags;                     // 0x228
    int nValue238 = 0;                          // 0x238
    int nValue23C = -1;                         // 0x23C
    int nValue240 = -1;                         // 0x240
    int nValue244 = 0;                          // 0x244
    void* pValue248 = nullptr;                  // 0x248
};
// 0x0000000140604640
static __declspec(noinline) void sub_0000000140604640(void* pUnused, Settings_140604640* pSettings)
{
    new (pSettings) Settings_140604640();
}
struct Object_1405C7B50;
struct Record_1405D0580
{
    char data[0x88];
};
Record_1405D0580* sub_00000001405D0580(Record_1405D0580* pTo, const Record_1405D0580& tFrom);   // 0x00000001405D0580

struct Rect_1405C7B50
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_1405C7B50
{
    Record_1405D0580 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_1405C7B50 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};
// 0x00000001405C7B50
static __declspec(noinline) void sub_00000001405C7B50(void* pContext, Object_1405C7B50* pThis, Object_1405C7B50* pFrom)
{
    sub_00000001405D0580(&pThis->aBuffers[0], *(const Record_1405D0580*)(&pFrom->aBuffers[0]));
    sub_00000001405D0580(&pThis->aBuffers[1], *(const Record_1405D0580*)(&pFrom->aBuffers[1]));
    sub_00000001405D0580(&pThis->aBuffers[2], *(const Record_1405D0580*)(&pFrom->aBuffers[2]));
    sub_00000001405D0580(&pThis->aBuffers[3], *(const Record_1405D0580*)(&pFrom->aBuffers[3]));
    pThis->n220 = pFrom->n220;
    pThis->n224 = pFrom->n224;
    pThis->tRect = pFrom->tRect;
    pThis->n238 = pFrom->n238;
    pThis->n23C = pFrom->n23C;
    pThis->n240 = pFrom->n240;
    pThis->n244 = pFrom->n244;
    pThis->p248 = pFrom->p248;
}
struct Object_14057D030
{
    void* aData[0x250 / 8];

    Object_14057D030() { sub_0000000140604640(nullptr, reinterpret_cast<Settings_140604640*>(this)); }
    Object_14057D030(const Object_14057D030& tOther) { sub_00000001405C7B50(nullptr, (Object_1405C7B50*)this, (Object_1405C7B50*)&tOther); }
    Object_14057D030(Object_14057D030&& tOther);   // 0x000000014057D030
};

struct Element_140575440;
struct Vector_1405D0C20;
struct Element_140575440 { char aData[0x250];
 ~Element_140575440(); // 0x000000014057D210
};


struct Vector_1405D0C20
{
    Element_140575440* pBegin;              // 0x00
    Element_140575440* pEnd;                // 0x08
    Element_140575440* pCapacity;           // 0x10
};

inline void DestroyRange_1405D0C20(Element_140575440* pFirst, Element_140575440* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140575440();
}
inline void Deallocate_1405D0C20(Element_140575440* pMemory)
{
    if (pMemory)
        sub_00000001406DC3E0()->Free(pMemory);
}
// 0x00000001405D0C20
static __declspec(noinline) void sub_00000001405D0C20(Vector_1405D0C20* pVector, Element_140575440* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140575440*& rFirst = pVector->pBegin;
    Element_140575440*& rLast = pVector->pEnd;
    Element_140575440*& rEnd = pVector->pCapacity;
    if (rFirst) {
        DestroyRange_1405D0C20(rFirst, rLast);
        Deallocate_1405D0C20(rFirst);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_14057D030>
{
public:
    typedef Object_14057D030 value_type;
    allocator() {}
    Object_14057D030* allocate(size_t n) { return static_cast<Object_14057D030*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_14057D030), alignof(Object_14057D030))); }
    void deallocate(Object_14057D030* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_14057D030* std::vector<Object_14057D030>::_Umove(Object_14057D030* pFirst, Object_14057D030* pLast, Object_14057D030* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_14057D030>::_Umove_if_noexcept(Object_14057D030* pFirst, Object_14057D030* pLast, Object_14057D030* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Object_14057D030>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Object_14057D030>::_Change_array(Object_14057D030* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405D0C20((Vector_1405D0C20*)(this), (Element_140575440*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_14057D030>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140604870
template<> template<> Object_14057D030* std::vector<Object_14057D030>::_Emplace_reallocate<>(Object_14057D030* const pWhere)
{
    Object_14057D030*& pFirst = _Mypair._Myval2._Myfirst;
    Object_14057D030*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_14057D030* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_14057D030>>::construct(_Getal(), pNew + nWhere);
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
