// EnTT 3.6 (MIT): resizes the table of pages of a sparse set.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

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

// A page of entities is freed through the game's allocator.
template <>
struct std::default_delete<entt::entity[]>
{
    void operator()(entt::entity* p) const { sub_00000001406DC3E0()->Free(p); }
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<std::unique_ptr<entt::entity[]>>
{
public:
    typedef std::unique_ptr<entt::entity[]> value_type;
    allocator() {}
    std::unique_ptr<entt::entity[]>* allocate(size_t n) { return static_cast<std::unique_ptr<entt::entity[]>*>(sub_00000001406DC3E0()->Allocate(n * sizeof(std::unique_ptr<entt::entity[]>), alignof(std::unique_ptr<entt::entity[]>))); }
    void deallocate(std::unique_ptr<entt::entity[]>* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<std::unique_ptr<entt::entity[]>>::_Xlength();   // 0x00000001401B4B70

// The library's own growth, half as much again, written out with the old capacity as a constant reference.
template<>
inline size_t std::vector<std::unique_ptr<entt::entity[]>>::_Calculate_growth(const size_t nSize) const
{
    const size_t& nOld = static_cast<size_t>(_Mypair._Myval2._Myend - _Mypair._Myval2._Myfirst);
    const auto nMax = max_size();
    if (nOld > nMax - nOld / 2)
        return nMax;
    const size_t nGrown = nOld + nOld / 2;
    if (nGrown < nSize)
        return nSize;
    return nGrown;
}
template __forceinline void std::vector<std::unique_ptr<entt::entity[]>>::_Change_array(std::unique_ptr<entt::entity[]>* const, const size_t, const size_t);
template __forceinline void std::vector<std::unique_ptr<entt::entity[]>>::_Resize_reallocate<std::_Value_init_tag>(const size_t, const std::_Value_init_tag&);
template __forceinline void std::vector<std::unique_ptr<entt::entity[]>>::_Resize<std::_Value_init_tag>(const size_t, const std::_Value_init_tag&);
// 0x000000014053CC70
template void std::vector<std::unique_ptr<entt::entity[]>>::resize(const size_t nSize);
