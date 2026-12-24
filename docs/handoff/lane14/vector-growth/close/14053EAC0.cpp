// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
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

struct Vector3
{
    float x, y, z;
    Vector3() {}
    Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
extern const Vector3 g_00000001415752A0;   // 0x00000001415752A0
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
struct Record_14053EAC0
{
    Head tHead;
    Tail tTail;
    Vector3 tScale;
    Record_14053EAC0(Vector3 t = g_00000001415752A0) { tScale = t;  }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14053EAC0>
{
public:
    typedef Record_14053EAC0 value_type;
    allocator() {}
    Record_14053EAC0* allocate(size_t n) { return static_cast<Record_14053EAC0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_14053EAC0), alignof(Record_14053EAC0))); }
    void deallocate(Record_14053EAC0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14053EAC0* std::vector<Record_14053EAC0>::_Umove(Record_14053EAC0* pFirst, Record_14053EAC0* pLast, Record_14053EAC0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14053EAC0>::_Umove_if_noexcept(Record_14053EAC0* pFirst, Record_14053EAC0* pLast, Record_14053EAC0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14053EAC0>::_Change_array(Record_14053EAC0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14053EAC0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14053EAC0*& pLast = _Mypair._Myval2._Mylast;
    Record_14053EAC0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14053EAC0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014053EAC0
template Record_14053EAC0* std::vector<Record_14053EAC0>::_Emplace_reallocate<>(Record_14053EAC0* const pWhere);
