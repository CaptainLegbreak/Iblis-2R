// EnTT 3.6 (MIT) internal::setter for a string data member: casts the value (a copy) and move-assigns it.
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

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Value_140582150
{
    Value_140582150(const Value_140582150& other);   // 0x0000000140111C30
    Value_140582150& operator=(Value_140582150&& other)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(other));
        return *this;
    }
    ~Value_140582150()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: inline storage
    char aInline[0xA0];                     // 0x18
};
struct Type_140582150
{
    Value_140582150 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140582150>::resolve() noexcept;   // 0x00000001405796D0
template<> entt::id_type entt::type_seq<Type_140582150>::value() noexcept;   // 0x000000014059B3D0
template<> bool entt::meta_any::allow_cast<Value_140582150>();   // 0x00000001405A45B0
template<> const Value_140582150* entt::meta_any::try_cast<const Value_140582150>();   // 0x00000001405BD150

// 0x0000000140581F10
template bool entt::internal::setter<Type_140582150, &Type_140582150::tValue>(entt::meta_handle, entt::meta_any);
