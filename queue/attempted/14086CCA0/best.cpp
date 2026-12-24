// Reads a terrain layer from a JSON object: its reflected members, a check that its textures are there and its clutter.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14086CCA0
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA0];              // 0x18

    __forceinline String_14086CCA0()
    {
        pData = aBuffer; nSize = 0; nCapacity = 15; bLocal = 1; pData[0] = 0; nCapacity = 0x9A;
    }
    bool Empty() const { return nSize == 0; }
    __forceinline ~String_14086CCA0()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Texture_14086CCA0
{
    char* pName;                     // 0x00
    unsigned long long nName;        // 0x08
    char aRest[0xA8];                // 0x10
};
struct Clutter_14086CCA0
{
    String_14086CCA0 tName;                  // 0x00
    int nB8 = 0;                     // 0xB8
    float fBC = 1.0f;                // 0xBC
    float fC0 = 1.0f;                // 0xC0
    float fC4 = 0.0f;                // 0xC4
    float fC8 = 0.0f;                // 0xC8
    float fCC = 180.0f;              // 0xCC
};
struct JsonValue_140675930;
struct Range_14086CCA0 { const JsonValue_140675930 *b, *e; auto begin() const { return b; } auto end() const { return e; } };
struct Vector_14086CCA0;
void Push_14086CCA0(Vector_14086CCA0* pVector, const Clutter_14086CCA0* pValue);   // 0x00000001408762D0
void PushR_14086CCA0(Vector_14086CCA0& tVector, const Clutter_14086CCA0& tValue);
struct Vector_14086CCA0
{
    __forceinline void P1(const Clutter_14086CCA0& t) { Push_14086CCA0(this, &t); }
    __forceinline void P2(const Clutter_14086CCA0& t) { auto* p = this; p->PushBack(t); }
    __forceinline void P3(Clutter_14086CCA0&& t) { PushBack(t); }

    Clutter_14086CCA0* pData;                // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bNotOwned : 1;

    bool Full() const { return nSize == nCapacity; }
    unsigned long long Size() const { return nSize; }
    unsigned long long Capacity() const { return nCapacity; }
    __forceinline bool TryPush(const Clutter_14086CCA0& t) { PushBack(t); return true; }
    __forceinline void Add(const Clutter_14086CCA0& t) { PushBack(t); }
    void PushBack(const Clutter_14086CCA0& tValue);   // 0x00000001408762D0
    // iblis: differs the same function, seen through the types this unit names
};
struct Layer_14086CCA0
{
    const char* szName;              // 0x000
    char aUnknown8[0x98];            // 0x008
    unsigned long long nAlbedo;      // 0x0A0
    char aUnknownA8[0xB0];           // 0x0A8
    unsigned long long nAlbedo2;     // 0x158
    char aUnknown160[0xB0];          // 0x160
    unsigned long long nNormal;      // 0x210
    char aUnknown218[0xB0];          // 0x218
    unsigned long long nNoise;       // 0x2C8
    char aUnknown2D0[0x190];         // 0x2D0
    Vector_14086CCA0 tClutter;               // 0x460
};
template<> const void* entt::any::basic_vtable<Layer_14086CCA0&>(const operation, const any&, const void*);   // 0x0000000140884E40
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Layer_14086CCA0>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Layer_14086CCA0>::resolve() noexcept;   // 0x0000000140875E10
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Clutter_14086CCA0&>(const operation, const any&, const void*);   // 0x0000000140884F20
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Clutter_14086CCA0>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Clutter_14086CCA0>::resolve() noexcept;   // 0x0000000140875AE0
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_14086CCA0;
struct JsonIterator_14086CCA0;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_14086CCA0 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_14086CCA0 MemberEnd() const;
    JsonValue_140675930& operator[](const char* pName) const;   // 0x00000001400F2590
    // iblis: differs RapidJSON's own name for it
    const JsonValue_140675930* Begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* End() const { return Begin() + nSize; }
};
struct JsonMember_14086CCA0
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_14086CCA0
{
    const JsonMember_14086CCA0* pMember;

    JsonIterator_14086CCA0(const JsonMember_14086CCA0* p) : pMember(p) {}
    const JsonMember_14086CCA0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_14086CCA0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_14086CCA0 JsonValue_140675930::MemberEnd() const { return JsonIterator_14086CCA0(reinterpret_cast<const JsonMember_14086CCA0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_14086CCA0 FindMember(const char* pName) const { return JsonIterator_14086CCA0(value.FindMember(pName).pMember); }
    JsonIterator_14086CCA0 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
static __forceinline void Add(Vector_14086CCA0& tVector, const Clutter_14086CCA0& tValue) { tVector.PushBack(tValue); }

static __forceinline void Append(Vector_14086CCA0& tVec, const Clutter_14086CCA0& t) { tVec.PushBack(t); }
static __forceinline void ReadClutter(const JsonValue_140675930& t, Vector_14086CCA0& tVec)
{
            Clutter_14086CCA0 tClutter;
            sub_0000000140675930(tClutter, entt::resolve<Clutter_14086CCA0>(), JsonObject_140675930(t));
            if (tClutter.tName.nSize != 0)
                tVec.PushBack(tClutter);
}
static __forceinline void ReadClutter2(const JsonValue_140675930& t, Layer_14086CCA0& tLayer)
{
            Clutter_14086CCA0 tClutter;
            sub_0000000140675930(tClutter, entt::resolve<Clutter_14086CCA0>(), JsonObject_140675930(t));
            if (tClutter.tName.nSize != 0)
                tLayer.tClutter.PushBack(tClutter);
}
// 0x000000014086CCA0
bool sub_000000014086CCA0(const JsonValue_140675930& tValue, Layer_14086CCA0& tLayer)
{
    sub_0000000140675930(tLayer, entt::resolve<Layer_14086CCA0>(), JsonObject_140675930(tValue));
    if (tLayer.nAlbedo == 0)
    {
        sub_0000000140B57020("Biome", 4, "<>", 0, "The terrain layer %s is missing Albedo texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nNormal == 0)
    {
        sub_0000000140B57020("Biome", 4, "<>", 0, "The terrain layer %s is missing Normal texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nAlbedo2 == 0)
    {
        sub_0000000140B57020("Biome", 4, "<>", 0, "The terrain layer %s is missing Albedo texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nNoise == 0)
    {
        sub_0000000140B57020("Biome", 4, "<>", 0, "The terrain layer %s is missing Noise texture.", tLayer.szName);
        return false;
    }
    if (tValue.FindMember("Clutter") != tValue.MemberEnd())
    {
        const JsonValue_140675930& tList = tValue["Clutter"];
        for (const JsonValue_140675930 *p = tList.Begin(), *pEnd = tList.End(); p != pEnd; ++p)
        {
            if (tLayer.tClutter.Full())
                break;
            Clutter_14086CCA0 tClutter;
            sub_0000000140675930(tClutter, entt::resolve<Clutter_14086CCA0>(), JsonObject_140675930(*p));
            if (tClutter.tName.nSize)
                tLayer.tClutter.PushBack(static_cast<const Clutter_14086CCA0&>(tClutter));
        }
    }
    return true;
}
