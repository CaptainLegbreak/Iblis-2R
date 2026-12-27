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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Resource_140757D50
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct Handle_1404D6450
{
    Resource_140757D50* pObject;            // 0x00
    void* pRefCount;                        // 0x08
};
struct BlzIntHashNode_14011B010
{
    BlzIntHashNode_14011B010* pNext;        // 0x00
    int nKey;                               // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode_14011B010** ppBuckets;   // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40
struct InsertResult_14011B010
{
    void* aIterator[3];                     // 0x00
    bool bInserted;                         // 0x18

    InsertResult_14011B010(const InsertResult_14011B010& tOther);
};
struct IntHashSet_14011B010 : BlzIntHashTable
{
    InsertResult_14011B010 Emplace(const int& key);   // 0x000000014011B010

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                BlzIntHashNode_14011B010* pNode = ppBuckets[i];
                while (pNode)
                {
                    BlzIntHashNode_14011B010* const pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
    __forceinline void Reserve(unsigned int nCount) { sub_0000000140086A40_Rehash(this, static_cast<unsigned long long>(static_cast<float>(nCount) / fMaxLoadFactor + 0.5f)); }
};
struct Settings_1404D6450
{
    char aData[0x78];                       // 0x00
    IntHashSet_14011B010 tSkills;           // 0x78
};
struct Context_1404D6780
{
    char aUnknown[0x38];                    // 0x00
    Settings_1404D6450 tSettings;                   // 0x38
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
template<> const void* entt::any::basic_vtable<Settings_1404D6450&>(const operation, const any&, const void*);   // 0x00000001404DACD0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Settings_1404D6450>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Settings_1404D6450>::resolve() noexcept;   // 0x00000001404D6BA0
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1404D6450;
struct JsonIterator_1404D6450;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1404D6450 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1404D6450 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_140675930* Begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* End() const { return Begin() + nSize; }
    const JsonValue_140675930& operator[](unsigned int n) const { return Begin()[n]; }
    int GetInt() const { return *reinterpret_cast<const int*>(this); }
};
struct JsonMember_1404D6450
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_1404D6450
{
    const JsonMember_1404D6450* pMember;

    JsonIterator_1404D6450(const JsonMember_1404D6450* p) : pMember(p) {}
    const JsonMember_1404D6450* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1404D6450 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1404D6450 JsonValue_140675930::MemberEnd() const { return JsonIterator_1404D6450(reinterpret_cast<const JsonMember_1404D6450*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_1404D6450 FindMember(const char* pName) const { return JsonIterator_1404D6450(value.FindMember(pName).pMember); }
    JsonIterator_1404D6450 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x30];
};
// rapidjson::Document
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    __forceinline ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970

    JsonValue_140675930 tValue;             // 0x00
    char aHead[0x10];                       // 0x10
    Member_0000000140064AF0 tMember;        // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Object_0000000140755B80& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    bool HasParseError() const { return nParseError != 0; }
};
// Parses a loaded file's text and says whether it holds an object; the name is for the log, which this build leaves out.
static __forceinline bool ParseObject(Object_0000000140755B80& tDocument, const Resource_140757D50& t, const char* pName)
{
    const char* const pText = t.pData;
    const unsigned long long nSize = t.nSize;
    MemoryStream tMemory(pText, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    return !tDocument.HasParseError() && tDocument.tValue.IsObject();
}

// 0x00000001404D6450
void sub_00000001404D6450(void* pUnused, const Handle_1404D6450& tResource, int nState)
{
    if (nState != 3)
        return;
    Object_0000000140755B80 tDocument;
    if (!ParseObject(tDocument, *tResource.pObject, "data/hd/global/excel/translation_settings.json"))
        return;
    Settings_1404D6450& tSettings = sub_00000001404D6780()->tSettings;
    const JsonObject_140675930 tReader(tDocument.tValue);
    sub_0000000140675930(tSettings, entt::resolve<Settings_1404D6450>(), tReader);
    tSettings.tSkills.Clear();
    const JsonIterator_1404D6450 it = JsonIterator_1404D6450(tDocument.tValue.FindMember("forceSequenceSkills").pMember);
    if (it != tDocument.tValue.MemberEnd())
    {
        tSettings.tSkills.Reserve(it->value.Size());
        for (const JsonValue_140675930 *p = it->value.Begin(), *pEnd = p + it->value.Size(); p != pEnd; ++p)
            tSettings.tSkills.Emplace(p->GetInt());
    }
}
