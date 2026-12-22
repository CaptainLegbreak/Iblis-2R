// EnTT 3.6 (MIT) internal::invoke for a function reflected with meta_factory::func: casts the four arguments, calls it
// and returns a copy of the object it gives by reference; the copy is too big for the any, so it goes on the heap.
// iblis: std:c++17
#include <new>
#include "entt/entt.hpp"

// D2R/Allocator.h's allocator with the current-allocator pointer local to this file: the link knew that nobody takes its
// address, so the load moves above the stores into the result.
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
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
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140BBCFD0
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140BBD020
    int Slot3() override;                                                          // 0x0000000140087430
    void Free(void* pMemory) override;                                             // 0x0000000140BBD100
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140BBD110
};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;              // 0x0000000141F2E780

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

struct Arg1_140899E80;
enum class Arg2_140899E80 : int;
struct Arg3_140899E80
{
    void* pValue;
};
struct Arg4_140899E80
{
    unsigned long long nValue;
    Arg4_140899E80(const Arg4_140899E80& other) : nValue(other.nValue) {}
};

struct Triple_140899E80
{
    float aValue[3];
};

struct alignas(16) Quad_140899E80
{
    float aValue[4];
};

// An optional value that copies the flag first and the value only when there is one.
struct Optional_140899E80
{
    union
    {
        Quad_140899E80 tValue;
        char cNone;
    };
    bool bHasValue;                         // 0x10

    Optional_140899E80(const Optional_140899E80& other) : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            tValue = other.tValue;
    }
};

struct Result_140899E80
{
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    int n00;                                // 0x00
    Triple_140899E80 t04;             // 0x04
    Optional_140899E80 t10;           // 0x10
};

template<> const void* entt::any::basic_vtable<Result_140899E80>(const operation, const any&, const void*);   // 0x00000001408C7E00
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_140899E80>::resolve() noexcept;   // 0x0000000140889940

template<> bool entt::meta_any::allow_cast<Arg1_140899E80*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_140899E80>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_140899E80>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_140899E80>();   // 0x00000001405A40F0
template<> Arg1_140899E80* const* entt::meta_any::try_cast<Arg1_140899E80* const>();   // 0x00000001405BC5C0
template<> const Arg2_140899E80* entt::meta_any::try_cast<const Arg2_140899E80>();   // 0x00000001405BC6A0
template<> const Arg3_140899E80* entt::meta_any::try_cast<const Arg3_140899E80>();   // 0x00000001405BC780
template<> const Arg4_140899E80* entt::meta_any::try_cast<const Arg4_140899E80>();   // 0x00000001405BC860

const Result_140899E80& sub_0000000140899CB0(Arg1_140899E80* pFirst, Arg2_140899E80 eSecond, Arg3_140899E80 tThird, Arg4_140899E80 tFourth);   // 0x0000000140899CB0

struct Type_140899E80;

// 0x0000000140899E80
template entt::meta_any entt::internal::invoke<Type_140899E80, &sub_0000000140899CB0, entt::as_is_t, 0, 1, 2, 3>(entt::meta_handle, entt::meta_any*, std::index_sequence<0, 1, 2, 3>);
