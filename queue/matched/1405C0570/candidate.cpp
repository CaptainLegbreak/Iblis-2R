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

// non-original observed bit-preserving member-copy view. Natural alignment gaps are deliberately left untouched; no extra storage is copied.
struct Record_57D790{unsigned char byte00;unsigned f04,f08,f0C,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34,f38,f3C,f40,f44,f48,f4C,f50,f54,f58;unsigned long long word60,word68;unsigned char byte70;unsigned f74;unsigned long long word78;unsigned char byte80;unsigned f84,f88,f8C,f90,f94,f98,f9C,fA0,fA4,fA8,fAC,fB0,fB4,fB8,fBC,fC0,fC4,fC8,fCC,fD0,fD4;
    Record_57D790(const Record_57D790& tOther);
};
// 0x000000014057D790
static __declspec(noinline) Record_57D790*sub_000000014057D790(Record_57D790*self,const Record_57D790*other){
self->byte00=other->byte00;
self->f04=other->f04;
self->f08=other->f08;
self->f0C=other->f0C;
self->f10=other->f10;
self->f14=other->f14;
self->f18=other->f18;
self->f1C=other->f1C;
self->f20=other->f20;
self->f24=other->f24;
self->f28=other->f28;
self->f2C=other->f2C;
self->f30=other->f30;
self->f34=other->f34;
self->f38=other->f38;
self->f3C=other->f3C;
self->f40=other->f40;
self->f44=other->f44;
self->f48=other->f48;
self->f4C=other->f4C;
self->f50=other->f50;
self->f54=other->f54;
self->f58=other->f58;
self->word60=other->word60;
self->word68=other->word68;
self->byte70=other->byte70;
self->f74=other->f74;
self->word78=other->word78;
self->byte80=other->byte80;
self->f84=other->f84;
self->f88=other->f88;
self->f8C=other->f8C;
self->f90=other->f90;
self->f94=other->f94;
self->f98=other->f98;
self->f9C=other->f9C;
self->fA0=other->fA0;
self->fA4=other->fA4;
self->fA8=other->fA8;
self->fAC=other->fAC;
self->fB0=other->fB0;
self->fB4=other->fB4;
self->fB8=other->fB8;
self->fBC=other->fBC;
self->fC0=other->fC0;
self->fC4=other->fC4;
self->fC8=other->fC8;
self->fCC=other->fCC;
self->fD0=other->fD0;
self->fD4=other->fD4;
return self;}

__forceinline Record_57D790::Record_57D790(const Record_57D790& tOther) { sub_000000014057D790(this, &tOther); }

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_57D790>
{
public:
    typedef Record_57D790 value_type;
    allocator() {}
    Record_57D790* allocate(size_t n) { return static_cast<Record_57D790*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_57D790), alignof(Record_57D790))); }
    void deallocate(Record_57D790* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_57D790* std::vector<Record_57D790>::_Umove(Record_57D790* pFirst, Record_57D790* pLast, Record_57D790* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_57D790>::_Umove_if_noexcept(Record_57D790* pFirst, Record_57D790* pLast, Record_57D790* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_57D790>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_57D790>::_Change_array(Record_57D790* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_57D790*& pFirst = _Mypair._Myval2._Myfirst;
    Record_57D790*& pLast = _Mypair._Myval2._Mylast;
    Record_57D790*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_57D790>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405C0570
template Record_57D790* std::vector<Record_57D790>::_Emplace_reallocate<const Record_57D790&>(Record_57D790* const pWhere, const Record_57D790& tValue);
