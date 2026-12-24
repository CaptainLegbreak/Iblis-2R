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

struct Arg1_140824900;
enum class Arg2_140824900 : int;
struct Arg3_140824900
{
    void* pValue;
};
struct Arg4_140824900
{
    unsigned long long nValue;
    Arg4_140824900(const Arg4_140824900& other) : nValue(other.nValue) {}
};

struct Result_140824900
{
    Result_140824900(const Result_140824900& other);   // 0x0000000140854430
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    unsigned long long aData[90];
};

template<> const void* entt::any::basic_vtable<Result_140824900>(const operation, const any&, const void*);   // 0x00000001408561E0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140824900>::resolve() noexcept;   // 0x0000000140818C00

template<> bool entt::meta_any::allow_cast<Arg1_140824900*>();   // 0x00000001405354C0
template<> bool entt::meta_any::allow_cast<Arg2_140824900>();   // 0x00000001405355C0
template<> bool entt::meta_any::allow_cast<Arg3_140824900>();   // 0x00000001405356C0
template<> bool entt::meta_any::allow_cast<Arg4_140824900>();   // 0x00000001405357C0
template<> Arg1_140824900* const* entt::meta_any::try_cast<Arg1_140824900* const>();   // 0x000000014054DAF0
template<> const Arg2_140824900* entt::meta_any::try_cast<const Arg2_140824900>();   // 0x000000014054DBD0
template<> const Arg3_140824900* entt::meta_any::try_cast<const Arg3_140824900>();   // 0x000000014054DCB0
template<> const Arg4_140824900* entt::meta_any::try_cast<const Arg4_140824900>();   // 0x000000014054DD90

const Result_140824900& sub_0000000140824600(Arg1_140824900* pFirst, Arg2_140824900 eSecond, Arg3_140824900 tThird, Arg4_140824900 tFourth);   // 0x0000000140824600
// iblis: differs the reflection casts the registry as a pointer and the value by copy; the call is the same

struct Type_140824900;

// 0x0000000140824900
template entt::meta_any entt::internal::invoke<Type_140824900, &sub_0000000140824600, entt::as_is_t, 0, 1, 2, 3>(entt::meta_handle, entt::meta_any*, std::index_sequence<0, 1, 2, 3>);
