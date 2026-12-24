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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Value_140513740
{
    Value_140513740(const Value_140513740& other);   // 0x00000001400F2880
    Value_140513740& operator=(Value_140513740&& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(other));
        return *this;
    }
    ~Value_140513740()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: inline storage
    char aInline[0xA0];                     // 0x18
};
struct Type_140513740
{
    Value_140513740 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140513740>::resolve() noexcept;   // 0x000000014050ACC0
template<> entt::id_type entt::type_seq<Type_140513740>::value() noexcept;   // 0x000000014052CAA0
template<> bool entt::meta_any::allow_cast<Value_140513740>();   // 0x0000000140535C80
template<> const Value_140513740* entt::meta_any::try_cast<const Value_140513740>();   // 0x000000014054E680

// 0x0000000140513500
template bool entt::internal::setter<Type_140513740, &Type_140513740::tValue>(entt::meta_handle, entt::meta_any);
