// EnTT 3.6 and RapidJSON (both MIT): fills an object's reflected members from a JSON object.
// iblis: std:c++17
#include "entt/entt.hpp"

// rapidjson::Value (16 bytes, 48-bit pointers) with the parts used here
struct JsonMember_140675930;

struct JsonValue_140675930
{
    enum Type { kNullType = 0, kFalseType = 1, kTrueType = 2, kObjectType = 3, kArrayType = 4, kStringType = 5, kNumberType = 6 };

    enum
    {
        kTypeMask = 0x07,
        kTrueFlag = 0x0A,
        kNumberFlag = 0x10,
        kIntFlag = 0x20,
        kUintFlag = 0x40,
        kInlineStrFlag = 0x1000,
    };

    union
    {
        int i;
        unsigned int u;
        char szShort[14];
        struct
        {
            char szText[14];
            unsigned short nFlags;
        } ss;
        struct
        {
            unsigned int nLength;
            unsigned int nHash;
            const char* szText;
        } s;
        struct
        {
            unsigned int nSize;
            unsigned int nCapacity;
            JsonMember_140675930* pMembers;
        } o;
        struct
        {
            char aPayload[14];
            unsigned short nFlags;
        } f;
    } data;

    Type GetType() const { return static_cast<Type>(data.f.nFlags & kTypeMask); }
    bool IsNumber() const { return (data.f.nFlags & kNumberFlag) != 0; }
    bool IsInt() const { return (data.f.nFlags & kIntFlag) != 0; }
    bool IsUint() const { return (data.f.nFlags & kUintFlag) != 0; }
    bool GetBool() const { return data.f.nFlags == kTrueFlag; }
    int GetInt() const { return data.i; }
    unsigned int GetUint() const { return data.u; }
    float GetFloat() const { return static_cast<float>(GetDouble()); }
    const char* GetString() const
    {
        return (data.ss.nFlags & kInlineStrFlag) ? data.ss.szText : reinterpret_cast<const char*>(reinterpret_cast<unsigned long long>(data.s.szText) & 0x0000FFFFFFFFFFFFull);
    }
    bool DataIsInline() const { return (data.f.nFlags & kInlineStrFlag) != 0; }
    double GetDouble() const;   // 0x00000001400C4D20
    JsonMember_140675930* GetMembers() const
    {
        return reinterpret_cast<JsonMember_140675930*>(reinterpret_cast<unsigned long long>(data.o.pMembers) & 0x0000FFFFFFFFFFFFull);
    }
};

struct JsonMember_140675930
{
    JsonValue_140675930 name;    // 0x00
    JsonValue_140675930 value;   // 0x10
};

// rapidjson::GenericMemberIterator
struct JsonIterator_140675930
{
    const JsonMember_140675930* ptr_;

    JsonIterator_140675930() : ptr_() {}
    explicit JsonIterator_140675930(const JsonMember_140675930* p) : ptr_(p) {}
    JsonIterator_140675930& operator++() { ++ptr_; return *this; }
    bool operator!=(JsonIterator_140675930 that) const { return ptr_ != that.ptr_; }
    const JsonMember_140675930& operator*() const { return *ptr_; }
    const JsonMember_140675930* operator->() const { return ptr_; }
};

// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& valueIn) : value(valueIn) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}

    JsonIterator_140675930 begin() const { return JsonIterator_140675930(value.GetMembers()); }
    JsonIterator_140675930 end() const { return JsonIterator_140675930(value.GetMembers() + value.data.o.nSize); }
};

template<> const void* entt::any::basic_vtable<bool>(const operation, const any&, const void*);           // 0x00000001404DA8E0
template<> const void* entt::any::basic_vtable<unsigned int>(const operation, const any&, const void*);   // 0x000000014068D3C0
template<> const void* entt::any::basic_vtable<int>(const operation, const any&, const void*);            // 0x00000001405CE8A0
template<> const void* entt::any::basic_vtable<float>(const operation, const any&, const void*);          // 0x00000001404DA7E0
template<> const void* entt::any::basic_vtable<const char*>(const operation, const any&, const void*);    // 0x000000014068D590
template<> void entt::meta_any::basic_vtable<bool>(const operation, const any&, void*);                   // 0x0000000140063C80
template<> void entt::meta_any::basic_vtable<unsigned int>(const operation, const any&, void*);           // 0x0000000140063C80
template<> void entt::meta_any::basic_vtable<int>(const operation, const any&, void*);                    // 0x0000000140063C80
template<> void entt::meta_any::basic_vtable<float>(const operation, const any&, void*);                  // 0x0000000140063C80
template<> void entt::meta_any::basic_vtable<const char*>(const operation, const any&, void*);            // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;           // 0x00000001404D6980
template<> entt::internal::meta_type_node* entt::internal::meta_node<unsigned int>::resolve() noexcept;   // 0x00000001406777F0
template<> entt::internal::meta_type_node* entt::internal::meta_node<int>::resolve() noexcept;            // 0x00000001405BA750
template<> entt::internal::meta_type_node* entt::internal::meta_node<float>::resolve() noexcept;          // 0x00000001404D6A90
template<> entt::internal::meta_type_node* entt::internal::meta_node<const char*>::resolve() noexcept;    // 0x0000000140678290

// Sets each member of the object that the JSON object names, going into nested objects.
// 0x0000000140675930
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object)
{
    for (const auto& [name, value] : object)
    {
        entt::meta_data data = type.data(entt::hashed_string::value(name.GetString()));
        if (!data)
            continue;
        const auto set = [&](auto&& v) { return data.set(instance, std::forward<decltype(v)>(v)); };
        switch (value.GetType())
        {
        case JsonValue_140675930::kFalseType:
        case JsonValue_140675930::kTrueType:
            set(value.GetBool());
            break;
        case JsonValue_140675930::kObjectType:
        {
            entt::meta_any inner = data.get(instance);
            sub_0000000140675930(inner, data.type(), value);
            set(inner);
            break;
        }
        case JsonValue_140675930::kNumberType:
            if (value.IsUint() && set(value.GetUint()))
                break;
            if (value.IsInt() && set(value.GetInt()))
                break;
            if (value.IsNumber())
                set(value.GetFloat());
            break;
        case JsonValue_140675930::kStringType:
            set(value.GetString());
            break;
        }
    }
}
