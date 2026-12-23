// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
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

struct Vector3
{
    float x, y, z;
    Vector3() {}
    Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
extern const Vector3 g_0000000141651040;   // 0x0000000141651040
struct Head
{
    Vector3 tPosition{0.0f, 0.0f, 0.0f};
    float f0C = 191.0f;
    float f10 = 191.0f;
    float f14 = 191.0f;
    float f18 = 191.0f;
    float f1C = 1.0f;
    float a20[3];
    int n2C = -1;
    float f30 = 4.0f;
    int n34 = -1;
    int n38 = 0;
    bool b3C;
    bool b3D = false;
    short n3E = 0;
};
struct Tail { unsigned int nEntity = 0xFFFFF; int n44 = 2; };
struct Record_1405AD3F0
{
    Head tHead;
    Tail tTail;
    Vector3 tScale;
    Record_1405AD3F0(Vector3 t = g_0000000141651040) { tScale = t;  }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405AD3F0>
{
public:
    typedef Record_1405AD3F0 value_type;
    allocator() {}
    Record_1405AD3F0* allocate(size_t n) { return static_cast<Record_1405AD3F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405AD3F0), alignof(Record_1405AD3F0))); }
    void deallocate(Record_1405AD3F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405AD3F0* std::vector<Record_1405AD3F0>::_Umove(Record_1405AD3F0* pFirst, Record_1405AD3F0* pLast, Record_1405AD3F0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405AD3F0>::_Umove_if_noexcept(Record_1405AD3F0* pFirst, Record_1405AD3F0* pLast, Record_1405AD3F0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405AD3F0>::_Change_array(Record_1405AD3F0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405AD3F0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405AD3F0*& pLast = _Mypair._Myval2._Mylast;
    Record_1405AD3F0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405AD3F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405AD3F0
template Record_1405AD3F0* std::vector<Record_1405AD3F0>::_Emplace_reallocate<>(Record_1405AD3F0* const pWhere);
