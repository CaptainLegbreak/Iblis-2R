// Reads the colour transforms of an item palette from a JSON file, as many as there is room for.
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
struct Handler_140804790
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140804790
{
    unsigned long long aWords[9];

    __forceinline ~Function_140804790()
    {
        Handler_140804790* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140804790*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140804790*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct String_140804790
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, the top bit: the text is in the object's own buffer
    char aBuffer[0xA0];                     // 0x18

    String_140804790(const char* pText);   // 0x0000000140064800
    __forceinline ~String_140804790()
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
    String_140804790 sPath;                         // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140804790 tOnLoaded;                   // 0xC0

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
struct Transform_140804790
{
    char aData[0x60];
};
template<> entt::internal::meta_type_node* entt::internal::meta_node<Transform_140804790>::resolve() noexcept;   // 0x0000000140818380
// iblis: differs EnTT's own name for it
// EnTT's meta_handle as this unit makes it: its constructor stands out of line here.
struct Handle_140804790
{
    char aData[sizeof(entt::meta_handle)];

    Handle_140804790(Transform_140804790& tValue);   // 0x000000014083F7E0
    Handle_140804790(const Handle_140804790& tOther);
    __forceinline ~Handle_140804790() {}
};
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140804790;
struct JsonIterator_140804790;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140804790 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140804790 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_140675930* Begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* End() const { return Begin() + nSize; }
    const JsonValue_140675930& operator[](unsigned int n) const { return Begin()[n]; }
};
struct JsonMember_140804790
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140804790
{
    const JsonMember_140804790* pMember;

    JsonIterator_140804790(const JsonMember_140804790* p) : pMember(p) {}
    const JsonMember_140804790* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140804790 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140804790 JsonValue_140675930::MemberEnd() const { return JsonIterator_140804790(reinterpret_cast<const JsonMember_140804790*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140804790 FindMember(const char* pName) const { return JsonIterator_140804790(value.FindMember(pName).pMember); }
    JsonIterator_140804790 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(Handle_140804790 instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
// iblis: differs EnTT's meta_handle, seen through the type whose constructor carries an address here
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x30];
};
// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(pSource + n), nSize(n) {}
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
// rapidjson::Document
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    __forceinline ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970
    Object_0000000140755B80& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270

    JsonValue_140675930 tValue;             // 0x00
    char aHead[0x10];                       // 0x10
    Member_0000000140064AF0 tMember;        // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58
};
struct Palette_140804790
{
    void Load(const char* pPath, Transform_140804790* pTransforms, unsigned long long nCount);
};

// 0x0000000140804790
void Palette_140804790::Load(const char* pPath, Transform_140804790* pTransforms, unsigned long long nCount)
{
    Handle_14057D210 tHandle = reinterpret_cast<Loader_140749CE0*>(sub_0000000140749CE0())->LoadResource(pPath, 0);
    Resource_140757D50* pResource = tHandle.pObject;
    if (pResource->nState.load(std::memory_order_relaxed) == 3)
    {
        Object_0000000140755B80 tDocument;
        const char* const pData = pResource->pData;
        const unsigned long long nSize = pResource->nSize;
        MemoryStream tBuffer(pData, nSize);
        EncodedInputStream tStream(tBuffer);
        tDocument.ParseStream(tStream);
        if (!tDocument.nParseError && tDocument.tValue.IsObject())
        {
            const JsonIterator_140804790 it = JsonIterator_140804790(tDocument.tValue.FindMember("transforms").pMember);
            if (it != tDocument.tValue.MemberEnd() && it->value.IsArray())
            {
                for (unsigned int i = 0; i < std::min(static_cast<unsigned int>(nCount), it->value.Size()); ++i)
                    sub_0000000140675930(pTransforms[i], entt::resolve<Transform_140804790>(), JsonObject_140675930(it->value[i]));
            }
        }
    }
}
