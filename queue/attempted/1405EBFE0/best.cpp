// Takes in the gameplay translation settings once their file is loaded: the reflected members, then the effect that plays
// when gold is picked up.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <atomic>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Resource_1407C88C0
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct Handle_1405EBFE0
{
    Resource_1407C88C0* pObject;            // 0x00
    void* pRefCount;                        // 0x08
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the text object goes by address and the returned address is not used
// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    struct { char aBuffer[16]; };           // 0x18

    String_140088E90() {}
    String_140088E90(String_140088E90&& other);   // 0x000000014005D060
    __forceinline ~String_140088E90()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Path_1405EBFE0 : String_140088E90
{
    char aMore[0x90];                       // 0x28

    __forceinline Path_1405EBFE0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x9A;
        bLocal = 1;
        aBuffer[0] = 0;
    }
    Path_1405EBFE0(const char* pText);   // 0x0000000140069D50
    __forceinline const char* c_str() const { return pData; }
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Effect_1405EBFE0
{
    char aUnknown[0xC4];                    // 0x00
    std::atomic<int> nRefs;                 // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8
    // An atomic load between the compiler barriers of its header.
    bool IsReady() const { return nState.load() == 4; }
};
void Release(void* pItem);   // 0x000000014091C340
// iblis: differs the call passes the object to release in rcx, so it takes one pointer argument
struct RefPtr_1405EBFE0
{
    Effect_1405EBFE0* pShared;                    // 0x00

    RefPtr_1405EBFE0() : pShared(nullptr) {}
    __forceinline RefPtr_1405EBFE0(const RefPtr_1405EBFE0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    __forceinline ~RefPtr_1405EBFE0()
    {
        if (pShared)
            Release(pShared);
    }
    __forceinline RefPtr_1405EBFE0& operator=(RefPtr_1405EBFE0&& t)
    {
        if (pShared)
            Release(pShared);
        pShared = t.pShared;
        t.pShared = nullptr;
        return *this;
    }
};
struct Lookup_1405EBFE0
{
    RefPtr_1405EBFE0 tShared;                    // 0x00
    bool bFlag;                             // 0x08
};
// The argument copies; the callee releases them.
struct Texture_1409541D0
{
    Effect_1405EBFE0* p;                    // 0x00

    __forceinline Texture_1409541D0(Effect_1405EBFE0* q) : p(q) { p->nRefs.fetch_add(1); }
    __forceinline Texture_1409541D0(const RefPtr_1405EBFE0& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1409541D0
{
    void* p;                                // 0x00
};
void sub_00000001409541D0(Texture_1409541D0* pTexture, Owner_1409541D0* pOwner);   // 0x00000001409541D0
// iblis: differs both classes go by address
// Finds a resource and starts its loading; the body of 0x14058B720 as verified, copied in with the compiler barriers
// that <atomic> puts around the load of the state.
struct Table_14058B720
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    Lookup_1405EBFE0 sub_00000001405AD0C0(void* pArg1);   // 0x00000001405AD0C0
    // iblis: differs no second argument is set for the call here

    __forceinline RefPtr_1405EBFE0 Find(const char* pPath)
    {
        const Lookup_1405EBFE0 tFound = sub_00000001405AD0C0((void*)pPath);
        Effect_1405EBFE0* const p = tFound.tShared.pShared;
        if (!p)
            return RefPtr_1405EBFE0();
        if (!p->IsReady() && !tFound.bFlag)
        {
            Owner_1409541D0 tNone;
            tNone.p = nullptr;
            Texture_1409541D0 tCopy(p);
            sub_00000001409541D0(&tCopy, &tNone);
        }
        return tFound.tShared;
    }
};
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Settings_1405EBFE0
{
    char aData[0x120];                      // 0x000
    RefPtr_1405EBFE0 tGoldPickup;                    // 0x120
};
struct Feature_1405EBFE0
{
    void* p00;                              // 0x00
    Settings_1405EBFE0 tSettings;                    // 0x08
    std::atomic<bool> bLoaded;              // 0x130
};
struct Context_140544FD0
{
    char aUnknown[0x30];                    // 0x00
    Feature_1405EBFE0* pFeature;                    // 0x30
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
template<> const void* entt::any::basic_vtable<Settings_1405EBFE0&>(const operation, const any&, const void*);   // 0x00000001405EDF40
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Settings_1405EBFE0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Settings_1405EBFE0>::resolve() noexcept;   // 0x00000001405EC800
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1405EBFE0;
struct JsonIterator_1405EBFE0;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1405EBFE0 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1405EBFE0 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_1406E5560* Begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* End() const { return Begin() + nSize; }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return Begin()[n]; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x400) != 0; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
};
struct JsonMember_1405EBFE0
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_1405EBFE0
{
    const JsonMember_1405EBFE0* pMember;

    JsonIterator_1405EBFE0(const JsonMember_1405EBFE0* p) : pMember(p) {}
    const JsonMember_1405EBFE0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1405EBFE0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1405EBFE0 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_1405EBFE0(reinterpret_cast<const JsonMember_1405EBFE0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_1405EBFE0 FindMember(const char* pName) const { return JsonIterator_1405EBFE0(value.FindMember(pName).pMember); }
    JsonIterator_1405EBFE0 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};
// rapidjson::Document
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    __forceinline ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    JsonValue_1406E5560 tValue;             // 0x00
    char aHead[0x10];                       // 0x10
    Member_000000014006A120 tMember;        // 0x20
};
bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
static __forceinline bool Parse(Object_00000001407C68F0& tDocument, const char* pText, unsigned long long nSize, const char* pName)
{
    return sub_00000001407C8A30(&tDocument, (void*)pText, (void*)nSize, (void*)pName);
}
static __forceinline String_140088E90 ToString(const JsonValue_1406E5560& tValue) { return Path_1405EBFE0(tValue.GetString()); }
static __forceinline void CopyText(Path_1405EBFE0& tTo, const JsonValue_1406E5560& tValue) { String_140088E90 tText = ToString(tValue); tTo.MoveFrom(tText); }
static __forceinline bool ReadString(const JsonValue_1406E5560& tValue, const char* pName, Path_1405EBFE0& tTo)
{
    const JsonIterator_1405EBFE0 it = JsonIterator_1405EBFE0(tValue.FindMember(pName).pMember);
    if (it != tValue.MemberEnd() && it->value.IsString())
    {
        CopyText(tTo, it->value);
        return true;
    }
    sub_0000000140069E00(&tTo, nullptr, 0);
    return false;
}

// 0x00000001405EBFE0
void sub_00000001405EBFE0(void* pUnused, const Handle_1405EBFE0& tResource, int nState)
{
    if (nState != 3)
    {
        sub_0000000140BD1C10("Init", 4, "<>", 0, "Failed to load (streamer error): %s", "data/hd/global/excel/gameplay_translation_settings.json");
        return;
    }
    Object_00000001407C68F0 tDocument;
    if (!Parse(tDocument, tResource.pObject->pData, tResource.pObject->nSize, "data/hd/global/excel/gameplay_translation_settings.json"))
    {
        sub_0000000140BD1C10("Init", 4, "<>", 0, "Failed to parse: %s", "data/hd/global/excel/gameplay_translation_settings.json");
        return;
    }
    if (!tDocument.tValue.IsObject())
    {
        sub_0000000140BD1C10("Init", 4, "<>", 0, "Failed to load (invalid format): %s", "data/hd/global/excel/gameplay_translation_settings.json");
        return;
    }
    Feature_1405EBFE0* const pFeature = sub_0000000140544FD0()->pFeature;
    if (!pFeature)
        return;
    Settings_1405EBFE0& tSettings = pFeature->tSettings;
    const JsonObject_1406E5560 tReader(tDocument.tValue);
    sub_00000001406E5560(tSettings, entt::resolve<Settings_1405EBFE0>(), tReader);
    Path_1405EBFE0 tPath;
    if (ReadString(tDocument.tValue, "goldPickupVFXFilename", tPath))
        tSettings.tGoldPickup = reinterpret_cast<Table_14058B720*>(reinterpret_cast<char*>(sub_000000014085BA30()) + 0x164C8)->Find(tPath.c_str());
    pFeature->bLoaded.store(true);
}
