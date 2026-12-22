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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_1408DE130
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA0];              // 0x18

    __forceinline String_1408DE130()
    {
        pData = aBuffer; nSize = 0; nCapacity = 15; bLocal = 1; pData[0] = 0; nCapacity = 0x9A;
    }
    bool Empty() const { return nSize == 0; }
    __forceinline ~String_1408DE130()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Texture_1408DE130
{
    char* pName;                     // 0x00
    unsigned long long nName;        // 0x08
    char aRest[0xA8];                // 0x10
};
struct Clutter_1408DE130
{
    String_1408DE130 tName;                  // 0x00
    int nB8 = 0;                     // 0xB8
    float fBC = 1.0f;                // 0xBC
    float fC0 = 1.0f;                // 0xC0
    float fC4 = 0.0f;                // 0xC4
    float fC8 = 0.0f;                // 0xC8
    float fCC = 180.0f;              // 0xCC
};
struct JsonValue_1406E5560;
struct Range_1408DE130 { const JsonValue_1406E5560 *b, *e; auto begin() const { return b; } auto end() const { return e; } };
struct Vector_1408DE130;
void Push_1408DE130(Vector_1408DE130* pVector, const Clutter_1408DE130* pValue);   // 0x00000001408E7700
void PushR_1408DE130(Vector_1408DE130& tVector, const Clutter_1408DE130& tValue);
struct Vector_1408DE130
{
    __forceinline void P1(const Clutter_1408DE130& t) { Push_1408DE130(this, &t); }
    __forceinline void P2(const Clutter_1408DE130& t) { auto* p = this; p->PushBack(t); }
    __forceinline void P3(Clutter_1408DE130&& t) { PushBack(t); }

    Clutter_1408DE130* pData;                // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bNotOwned : 1;

    bool Full() const { return nSize == nCapacity; }
    unsigned long long Size() const { return nSize; }
    unsigned long long Capacity() const { return nCapacity; }
    __forceinline bool TryPush(const Clutter_1408DE130& t) { PushBack(t); return true; }
    __forceinline void Add(const Clutter_1408DE130& t) { PushBack(t); }
    void PushBack(const Clutter_1408DE130& tValue);   // 0x00000001408E7700
    // iblis: differs the same function, seen through the types this unit names
};
struct Layer_1408DE130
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
    Vector_1408DE130 tClutter;               // 0x460
};
template<> const void* entt::any::basic_vtable<Layer_1408DE130&>(const operation, const any&, const void*);   // 0x00000001408F6280
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Layer_1408DE130>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Layer_1408DE130>::resolve() noexcept;   // 0x00000001408E7240
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Clutter_1408DE130&>(const operation, const any&, const void*);   // 0x00000001408F6360
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Clutter_1408DE130>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Clutter_1408DE130>::resolve() noexcept;   // 0x00000001408E6F10
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1408DE130;
struct JsonIterator_1408DE130;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1408DE130 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1408DE130 MemberEnd() const;
    JsonValue_1406E5560& operator[](const char* pName) const;   // 0x0000000140111940
    // iblis: differs RapidJSON's own name for it
    const JsonValue_1406E5560* Begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* End() const { return Begin() + nSize; }
};
struct JsonMember_1408DE130
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_1408DE130
{
    const JsonMember_1408DE130* pMember;

    JsonIterator_1408DE130(const JsonMember_1408DE130* p) : pMember(p) {}
    const JsonMember_1408DE130* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1408DE130 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1408DE130 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_1408DE130(reinterpret_cast<const JsonMember_1408DE130*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_1408DE130 FindMember(const char* pName) const { return JsonIterator_1408DE130(value.FindMember(pName).pMember); }
    JsonIterator_1408DE130 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
static __forceinline void Add(Vector_1408DE130& tVector, const Clutter_1408DE130& tValue) { tVector.PushBack(tValue); }

static __forceinline void Append(Vector_1408DE130& tVec, const Clutter_1408DE130& t) { tVec.PushBack(t); }
static __forceinline void ReadClutter(const JsonValue_1406E5560& t, Vector_1408DE130& tVec)
{
            Clutter_1408DE130 tClutter;
            sub_00000001406E5560(tClutter, entt::resolve<Clutter_1408DE130>(), JsonObject_1406E5560(t));
            if (tClutter.tName.nSize != 0)
                tVec.PushBack(tClutter);
}
static __forceinline void ReadClutter2(const JsonValue_1406E5560& t, Layer_1408DE130& tLayer)
{
            Clutter_1408DE130 tClutter;
            sub_00000001406E5560(tClutter, entt::resolve<Clutter_1408DE130>(), JsonObject_1406E5560(t));
            if (tClutter.tName.nSize != 0)
                tLayer.tClutter.PushBack(tClutter);
}
// 0x00000001408DE130
bool sub_00000001408DE130(const JsonValue_1406E5560& tValue, Layer_1408DE130& tLayer)
{
    sub_00000001406E5560(tLayer, entt::resolve<Layer_1408DE130>(), JsonObject_1406E5560(tValue));
    if (tLayer.nAlbedo == 0)
    {
        sub_0000000140BD1C10("Biome", 4, "<>", 0, "The terrain layer %s is missing Albedo texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nNormal == 0)
    {
        sub_0000000140BD1C10("Biome", 4, "<>", 0, "The terrain layer %s is missing Normal texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nAlbedo2 == 0)
    {
        sub_0000000140BD1C10("Biome", 4, "<>", 0, "The terrain layer %s is missing Albedo texture.", tLayer.szName);
        return false;
    }
    if (tLayer.nNoise == 0)
    {
        sub_0000000140BD1C10("Biome", 4, "<>", 0, "The terrain layer %s is missing Noise texture.", tLayer.szName);
        return false;
    }
    if (tValue.FindMember("Clutter") != tValue.MemberEnd())
    {
        const JsonValue_1406E5560& tList = tValue["Clutter"];
        for (const JsonValue_1406E5560 *p = tList.Begin(), *pEnd = tList.End(); p != pEnd; ++p)
        {
            if (tLayer.tClutter.Full())
                break;
            Clutter_1408DE130 tClutter;
            sub_00000001406E5560(tClutter, entt::resolve<Clutter_1408DE130>(), JsonObject_1406E5560(*p));
            if (tClutter.tName.nSize)
                tLayer.tClutter.PushBack(static_cast<const Clutter_1408DE130&>(tClutter));
        }
    }
    return true;
}
