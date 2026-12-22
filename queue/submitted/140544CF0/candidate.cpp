// Takes in the translation settings once their file is loaded: the reflected members, then the list of skills.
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
struct Resource_1407C88C0
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct Handle_140544CF0
{
    Resource_1407C88C0* pObject;            // 0x00
    void* pRefCount;                        // 0x08
};
struct BlzIntHashNode_140140430
{
    BlzIntHashNode_140140430* pNext;        // 0x00
    int nKey;                               // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode_140140430** ppBuckets;   // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140097090
struct InsertResult_140140430
{
    void* aIterator[3];                     // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140140430(const InsertResult_140140430& tOther);
};
struct IntHashSet_140140430 : BlzIntHashTable
{
    InsertResult_140140430 Emplace(const int& key);   // 0x0000000140140430

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                BlzIntHashNode_140140430* pNode = ppBuckets[i];
                while (pNode)
                {
                    BlzIntHashNode_140140430* const pNext = pNode->pNext;
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    __forceinline void Reserve(unsigned int nCount) { sub_0000000140097090_Rehash(this, static_cast<unsigned long long>(static_cast<float>(nCount) / fMaxLoadFactor + 0.5f)); }
};
struct Settings_140544CF0
{
    char aData[0x78];                       // 0x00
    IntHashSet_140140430 tSkills;           // 0x78
};
struct Context_140544FD0
{
    char aUnknown[0x38];                    // 0x00
    Settings_140544CF0 tSettings;                   // 0x38
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
template<> const void* entt::any::basic_vtable<Settings_140544CF0&>(const operation, const any&, const void*);   // 0x0000000140549530
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Settings_140544CF0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Settings_140544CF0>::resolve() noexcept;   // 0x00000001405453F0
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140544CF0;
struct JsonIterator_140544CF0;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140544CF0 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140544CF0 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_1406E5560* Begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* End() const { return Begin() + nSize; }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return Begin()[n]; }
    int GetInt() const { return *reinterpret_cast<const int*>(this); }
};
struct JsonMember_140544CF0
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140544CF0
{
    const JsonMember_140544CF0* pMember;

    JsonIterator_140544CF0(const JsonMember_140544CF0* p) : pMember(p) {}
    const JsonMember_140544CF0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140544CF0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140544CF0 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140544CF0(reinterpret_cast<const JsonMember_140544CF0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140544CF0 FindMember(const char* pName) const { return JsonIterator_140544CF0(value.FindMember(pName).pMember); }
    JsonIterator_140544CF0 MemberEnd() const { return value.MemberEnd(); }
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
// Parses a loaded file's text and says whether it holds an object.
static __forceinline bool ParseObject(Object_00000001407C68F0& tDocument, const char* pText, unsigned long long nSize, const char* pName)
{
    return sub_00000001407C8A30(&tDocument, (void*)pText, (void*)nSize, (void*)pName) && tDocument.tValue.IsObject();
}

// 0x0000000140544CF0
void sub_0000000140544CF0(void* pUnused, const Handle_140544CF0& tResource, int nState)
{
    if (nState != 3)
        return;
    Object_00000001407C68F0 tDocument;
    if (!ParseObject(tDocument, tResource.pObject->pData, tResource.pObject->nSize, "data/hd/global/excel/translation_settings.json"))
        return;
    Settings_140544CF0& tSettings = sub_0000000140544FD0()->tSettings;
    const JsonObject_1406E5560 tReader(tDocument.tValue);
    sub_00000001406E5560(tSettings, entt::resolve<Settings_140544CF0>(), tReader);
    tSettings.tSkills.Clear();
    const JsonIterator_140544CF0 it = JsonIterator_140544CF0(tDocument.tValue.FindMember("forceSequenceSkills").pMember);
    if (it != tDocument.tValue.MemberEnd())
    {
        tSettings.tSkills.Reserve(it->value.Size());
        for (const JsonValue_1406E5560 *p = it->value.Begin(), *pEnd = p + it->value.Size(); p != pEnd; ++p)
            tSettings.tSkills.Emplace(p->GetInt());
    }
}
