// EnTT 3.6 (MIT): a meta_any made from a C string: the text becomes the 0x48-byte string value (built on the stack,
// then moved into the heap copy the any owns).
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_140547F20
{
    struct Uninit {};
    explicit Value_140547F20(Uninit) {}
    Value_140547F20(Value_140547F20&& other);   // 0x00000001401B0520
    ~Value_140547F20()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x30];                     // 0x18
};
struct String_140035890;
String_140035890* sub_00000001400AD430(String_140035890* pString, const char* pText);   // 0x00000001400AD430

template<> const void* entt::any::basic_vtable<Value_140547F20>(const operation, const any&, const void*);   // 0x0000000140549230
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140547F20>::resolve() noexcept;   // 0x00000001405450C0

// 0x000000014086B1C0
entt::meta_any sub_000000014086B1C0(const char* const* ppText)
{
    Value_140547F20 tText{ Value_140547F20::Uninit{} };
    sub_00000001400AD430((String_140035890*)&tText, *ppText);
    return entt::meta_any{ std::move(tText) };
}
