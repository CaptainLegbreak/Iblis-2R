// Reads the colour transforms of an item palette from a JSON file, 21 for each of nine classes.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <algorithm>
#include <atomic>
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A resource's state, text and size.
struct Resource_140757D50
{
    // Atomic in the image: the loader 0x14074A160 sets it with a locked compare-exchange (0x1407BA2CD), 0x14074B390 with an
    // exchange (0x1407BB298).
    std::atomic<int> nState;                // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Handle_14057D210
{
    Resource_140757D50* pObject;            // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline ~Handle_14057D210()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_140804A50
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140804A50
{
    unsigned long long aWords[9];

    __forceinline ~Function_140804A50()
    {
        Handler_140804A50* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140804A50*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140804A50*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct String_140804A50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, the top bit: the text is in the object's own buffer
    char aBuffer[0xA0];                     // 0x18

    String_140804A50(const char* pText);   // 0x0000000140064800
    __forceinline ~String_140804A50()
    {
        if (nCapacity >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// A request to load one file: its path, a priority and what to call once it is loaded.
struct Object_140061370
{
    String_140804A50 sPath;                         // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140804A50 tOnLoaded;                   // 0xC0

    __forceinline Object_140061370(const char* pPath) : sPath(pPath)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
};
struct Loader_140749CE0
{
    Handle_14057D210 LoadResource(const Object_140061370& tRequest, int nMode);   // 0x000000014074A0B0
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
struct Transform_140804A50
{
    char aData[0x60];
};
template<> entt::internal::meta_type_node* entt::internal::meta_node<Transform_140804A50>::resolve() noexcept;   // 0x0000000140818380
// iblis: differs EnTT's own name for it
// EnTT's meta_handle as this unit makes it: its constructor stands out of line here.
struct Handle_140804A50
{
    char aData[sizeof(entt::meta_handle)];

    Handle_140804A50(Transform_140804A50& tValue);   // 0x000000014083F7E0
    Handle_140804A50(const Handle_140804A50& tOther);
    __forceinline ~Handle_140804A50() {}
};
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140804A50;
struct JsonIterator_140804A50;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140804A50 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140804A50 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_140675930* Begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* End() const { return Begin() + nSize; }
    const JsonValue_140675930& operator[](unsigned int n) const { return Begin()[static_cast<unsigned long long>(n)]; }
    const JsonValue_140675930& At(unsigned int n) const { return Begin()[n]; }
};
struct JsonMember_140804A50
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140804A50
{
    const JsonMember_140804A50* pMember;

    JsonIterator_140804A50(const JsonMember_140804A50* p) : pMember(p) {}
    const JsonMember_140804A50* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140804A50 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140804A50 JsonValue_140675930::MemberEnd() const { return JsonIterator_140804A50(reinterpret_cast<const JsonMember_140804A50*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140804A50 FindMember(const char* pName) const { return JsonIterator_140804A50(value.FindMember(pName).pMember); }
    JsonIterator_140804A50 MemberEnd() const { return value.MemberEnd(); }
};
// rapidjson::GenericArray
struct JsonArray_140804A50
{
    const JsonValue_140675930& value;

    JsonArray_140804A50(const JsonValue_140675930& tValue) : value(tValue) {}
    unsigned int Size() const { return value.Size(); }
    const JsonValue_140675930& operator[](unsigned int n) const { return value[n]; }
};
void sub_0000000140675930(Handle_140804A50 instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
// iblis: differs EnTT's meta_handle, seen through the type whose constructor carries an address here
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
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
};
bool sub_0000000140758270(Object_0000000140755B80* pObject, void* p2, void* p3, void* p4);   // 0x0000000140758270
struct Palette_140804A50
{
    void Load(void* pUnused, Transform_140804A50 (*pTransforms)[21]);
};

// 0x0000000140804A50
void Palette_140804A50::Load(void* pUnused, Transform_140804A50 (*pTransforms)[21])
{
    Handle_14057D210 tHandle = reinterpret_cast<Loader_140749CE0*>(sub_0000000140749CE0())->LoadResource("data/hd/global/palette/itemtransforms.json", 0);
    Resource_140757D50* pResource = tHandle.pObject;
    if (pResource->nState.load(std::memory_order_relaxed) == 3)
    {
        Object_0000000140755B80 tDocument;
        if (sub_0000000140758270(&tDocument, (void*)pResource->pData, (void*)pResource->nSize, (void*)"unknown file") && tDocument.tValue.IsObject())
        {
            const JsonIterator_140804A50 itClasses = JsonIterator_140804A50(tDocument.tValue.FindMember("classes").pMember);
            if (itClasses != tDocument.tValue.MemberEnd() && itClasses->value.IsArray())
            {
                const JsonArray_140804A50 tClasses(itClasses->value);
                for (unsigned int i = 0; i < std::min(9u, tClasses.Size()); ++i)
                {
                    const JsonValue_140675930* pClass = &tClasses[i]; const JsonObject_140675930 tClass(*pClass);
                    const JsonIterator_140804A50 it = JsonIterator_140804A50(tClass.FindMember("transforms").pMember);
                    if (it != JsonObject_140675930(tClass).MemberEnd() && it->value.IsArray())
                    {
                        const JsonArray_140804A50 tList(it->value);
                        for (unsigned int j = 0; j < std::min(21u, tList.Size()); ++j)
                            sub_0000000140675930(pTransforms[i][j], entt::resolve<Transform_140804A50>(), JsonObject_140675930(tList[j]));
                    }
                }
            }
        }
    }
}
