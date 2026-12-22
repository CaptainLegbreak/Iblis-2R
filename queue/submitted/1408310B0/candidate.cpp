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

struct Arg1_1408310B0;
enum class Arg2_1408310B0 : int;
struct Arg3_1408310B0
{
    void* pValue;
};
struct Arg4_1408310B0
{
    unsigned long long nValue;
    Arg4_1408310B0(const Arg4_1408310B0& other) : nValue(other.nValue) {}
};

struct Part0_1408310B0
{
    Part0_1408310B0(const Part0_1408310B0& other);   // 0x0000000140111C30

    unsigned long long aData[23];
};

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Handle_1408310B0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1408310B0(const Handle_1408310B0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Result_1408310B0
{
    static void* operator new(size_t nSize) noexcept { void* pNew = GetAllocator()->Allocate(nSize, 16); if (!pNew) return nullptr; return pNew; }
    static void* operator new(size_t, void* pPlace) noexcept { void* pNew = pPlace; if (!pNew) return nullptr; return pNew; }

    Part0_1408310B0 t00;                    // 0x00
    Handle_1408310B0 tB8;                   // 0xB8
};

template<> const void* entt::any::basic_vtable<Result_1408310B0>(const operation, const any&, const void*);   // 0x000000014083B830
template<> entt::internal::meta_type_node* entt::internal::meta_node<Result_1408310B0>::resolve() noexcept;   // 0x000000014082CD50

template<> bool entt::meta_any::allow_cast<Arg1_1408310B0*>();   // 0x00000001405A3DF0
template<> bool entt::meta_any::allow_cast<Arg2_1408310B0>();   // 0x00000001405A3EF0
template<> bool entt::meta_any::allow_cast<Arg3_1408310B0>();   // 0x00000001405A3FF0
template<> bool entt::meta_any::allow_cast<Arg4_1408310B0>();   // 0x00000001405A40F0
template<> Arg1_1408310B0* const* entt::meta_any::try_cast<Arg1_1408310B0* const>();   // 0x00000001405BC5C0
template<> const Arg2_1408310B0* entt::meta_any::try_cast<const Arg2_1408310B0>();   // 0x00000001405BC6A0
template<> const Arg3_1408310B0* entt::meta_any::try_cast<const Arg3_1408310B0>();   // 0x00000001405BC780
template<> const Arg4_1408310B0* entt::meta_any::try_cast<const Arg4_1408310B0>();   // 0x00000001405BC860

const Result_1408310B0& sub_0000000140830E50(Arg1_1408310B0* pFirst, Arg2_1408310B0 eSecond, Arg3_1408310B0 tThird, Arg4_1408310B0 tFourth);   // 0x0000000140830E50
// iblis: differs the reflection casts the registry as a pointer and the value by copy; the call is the same

struct Type_1408310B0;

// 0x00000001408310B0
template entt::meta_any entt::internal::invoke<Type_1408310B0, &sub_0000000140830E50, entt::as_is_t, 0, 1, 2, 3>(entt::meta_handle, entt::meta_any*, std::index_sequence<0, 1, 2, 3>);
