// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the four arguments, calls it
// and returns a copy of the object it gives by reference; the copy is too big for the any, so it goes on the heap.
// iblis: std:c++17
#include <new>
#include "entt/entt.hpp"

// D2R/Allocator.h's allocator with the current-allocator pointer local to this file: the link knew that nobody takes its
// address, so the load moves above the stores into the result.
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};

struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140B42F80
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140B42FD0
    int Slot3() override;                                                          // 0x0000000140078600
    void Free(void* pMemory) override;                                             // 0x0000000140B430B0
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140B430C0
};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;              // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}

// Sized delete, which the compiler calls from deleting destructors (inlined everywhere in the image).
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Arg1_1405C4F40;
enum class Arg2_1405C4F40 : int;
struct Arg3_1405C4F40
{
    void* pValue;
};
struct Arg4_1405C4F40
{
    unsigned long long nValue;
    Arg4_1405C4F40(const Arg4_1405C4F40& other) : nValue(other.nValue) {}
};

struct Result_1405C4F40
{
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    int aData[24];
};

template<> const void* entt::any::basic_vtable<Result_1405C4F40>(const operation, const any&, const void*);   // 0x00000001405CEC20
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1405C4F40>::resolve() noexcept;   // 0x00000001405BA200

template<> bool entt::meta_any::allow_cast<Arg1_1405C4F40*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_1405C4F40>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_1405C4F40>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_1405C4F40>();   // 0x00000001405357C0
template<> Arg1_1405C4F40* const* entt::meta_any::try_cast<Arg1_1405C4F40* const>();   // 0x000000014054DAF0
template<> const Arg2_1405C4F40* entt::meta_any::try_cast<const Arg2_1405C4F40>();   // 0x000000014054DBD0
template<> const Arg3_1405C4F40* entt::meta_any::try_cast<const Arg3_1405C4F40>();   // 0x000000014054DCB0
template<> const Arg4_1405C4F40* entt::meta_any::try_cast<const Arg4_1405C4F40>();   // 0x000000014054DD90

const Result_1405C4F40& sub_00000001405C4D00(Arg1_1405C4F40* pFirst, Arg2_1405C4F40 eSecond, Arg3_1405C4F40 tThird, Arg4_1405C4F40 tFourth);   // 0x00000001405C4D00

struct Type_1405C4F40;

// 0x00000001405C4F40
template entt::meta_any entt::internal::invoke<Type_1405C4F40, &sub_00000001405C4D00, entt::as_is_t, 0, 1, 2, 3>(entt::meta_handle, entt::meta_any*, std::index_sequence<0, 1, 2, 3>);
