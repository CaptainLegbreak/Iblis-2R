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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// A resource's state, text and size.
struct Resource_1407C88C0
{
    // Atomic in the image: the loader 0x1407B9E10 sets it with a locked compare-exchange (0x1407BA2CD), 0x1407BB1A0 with an
    // exchange (0x1407BB298).
    std::atomic<int> nState;                // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Handle_1405EBE50
{
    Resource_1407C88C0* pObject;            // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline ~Handle_1405EBE50()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140875C40
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140875C40
{
    unsigned long long aWords[9];

    __forceinline ~Function_140875C40()
    {
        Handler_140875C40* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140875C40*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140875C40*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct String_140875C40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, the top bit: the text is in the object's own buffer
    char aBuffer[0xA0];                     // 0x18

    String_140875C40(const char* pText);   // 0x0000000140069D50
    __forceinline ~String_140875C40()
    {
        if (nCapacity >= 0)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// A request to load one file: its path, a priority and what to call once it is loaded.
struct Object_140066270
{
    String_140875C40 sPath;                         // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140875C40 tOnLoaded;                   // 0xC0

    __forceinline Object_140066270(const char* pPath) : sPath(pPath)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
};
struct Loader_1407B9990
{
    Handle_1405EBE50 LoadResource(const Object_140066270& tRequest, int nMode);   // 0x00000001407B9D60
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
struct Transform_140875C40
{
    char aData[0x60];
};
template<> entt::internal::meta_type_node* entt::internal::meta_node<Transform_140875C40>::resolve() noexcept;   // 0x0000000140889720
// iblis: differs EnTT's own name for it
// EnTT's meta_handle as this unit makes it: its constructor stands out of line here.
struct Handle_140875C40
{
    char aData[sizeof(entt::meta_handle)];

    Handle_140875C40(Transform_140875C40& tValue);   // 0x00000001408B0BE0
    Handle_140875C40(const Handle_140875C40& tOther);
    __forceinline ~Handle_140875C40() {}
};
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140875C40;
struct JsonIterator_140875C40;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140875C40 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140875C40 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_1406E5560* Begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* End() const { return Begin() + nSize; }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return Begin()[static_cast<unsigned long long>(n)]; }
    const JsonValue_1406E5560& At(unsigned int n) const { return Begin()[n]; }
};
struct JsonMember_140875C40
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140875C40
{
    const JsonMember_140875C40* pMember;

    JsonIterator_140875C40(const JsonMember_140875C40* p) : pMember(p) {}
    const JsonMember_140875C40* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140875C40 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140875C40 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140875C40(reinterpret_cast<const JsonMember_140875C40*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140875C40 FindMember(const char* pName) const { return JsonIterator_140875C40(value.FindMember(pName).pMember); }
    JsonIterator_140875C40 MemberEnd() const { return value.MemberEnd(); }
};
// rapidjson::GenericArray
struct JsonArray_140875C40
{
    const JsonValue_1406E5560& value;

    JsonArray_140875C40(const JsonValue_1406E5560& tValue) : value(tValue) {}
    unsigned int Size() const { return value.Size(); }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return value[n]; }
};
void sub_00000001406E5560(Handle_140875C40 instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
// iblis: differs EnTT's meta_handle, seen through the type whose constructor carries an address here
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
struct Palette_140875C40
{
    void Load(void* pUnused, Transform_140875C40 (*pTransforms)[21]);
};

// 0x0000000140875C40
void Palette_140875C40::Load(void* pUnused, Transform_140875C40 (*pTransforms)[21])
{
    Handle_1405EBE50 tHandle = reinterpret_cast<Loader_1407B9990*>(sub_00000001407B9990())->LoadResource("data/hd/global/palette/itemtransforms.json", 0);
    Resource_1407C88C0* pResource = tHandle.pObject;
    if (pResource->nState.load(std::memory_order_relaxed) == 3)
    {
        Object_00000001407C68F0 tDocument;
        if (sub_00000001407C8A30(&tDocument, (void*)pResource->pData, (void*)pResource->nSize, (void*)"unknown file") && tDocument.tValue.IsObject())
        {
            const JsonIterator_140875C40 itClasses = JsonIterator_140875C40(tDocument.tValue.FindMember("classes").pMember);
            if (itClasses != tDocument.tValue.MemberEnd() && itClasses->value.IsArray())
            {
                const JsonArray_140875C40 tClasses(itClasses->value);
                for (unsigned int i = 0; i < std::min(9u, tClasses.Size()); ++i)
                {
                    const JsonValue_1406E5560* pClass = &tClasses[i]; const JsonObject_1406E5560 tClass(*pClass);
                    const JsonIterator_140875C40 it = JsonIterator_140875C40(tClass.FindMember("transforms").pMember);
                    if (it != JsonObject_1406E5560(tClass).MemberEnd() && it->value.IsArray())
                    {
                        const JsonArray_140875C40 tList(it->value);
                        for (unsigned int j = 0; j < std::min(21u, tList.Size()); ++j)
                            sub_00000001406E5560(pTransforms[i][j], entt::resolve<Transform_140875C40>(), JsonObject_1406E5560(tList[j]));
                    }
                }
            }
        }
    }
}
