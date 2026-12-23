// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct Value
{
    float a[45];
    
};

struct Value;
Value* sub_0000000140839A40(const Value*, const Value*, Value*);   // 0x0000000140839A40
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Value>
{
public:
    typedef Value value_type;
    allocator() {}
    Value* allocate(size_t n) { return static_cast<Value*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Value), alignof(Value))); }
    void deallocate(Value* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Value* std::vector<Value>::_Umove(Value* pFirst, Value* pLast, Value* pTo) { return (Value*)sub_0000000140839A40((const Value*)(pFirst), (const Value*)(pLast), (Value*)(pTo)); }
template<> __forceinline void std::vector<Value>::_Umove_if_noexcept(Value* pFirst, Value* pLast, Value* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Value>::_Change_array(Value* const pNew, const size_t nSize, const size_t nCapacity)
{
    Value*& pFirst = _Mypair._Myval2._Myfirst;
    Value*& pLast = _Mypair._Myval2._Mylast;
    Value*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Value>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Value* std::vector<Value>::_Emplace_reallocate<const Value&>(Value* const pWhere, const Value& tValue)
{
    Value*& pFirst = _Mypair._Myval2._Myfirst;
    Value*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Value* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Value>>::construct(_Getal(), pNew + nWhere, std::forward<const Value&>(tValue));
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

template decltype(auto)
// 0x0000000140835410
std::vector<Value>::emplace_back<const Value&>(const Value& tValue);
