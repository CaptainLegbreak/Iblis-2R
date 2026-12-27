// Reads the colour transforms of an item's colour shifts from a JSON text: eight standard entries, and entries with an index
// of their own, which go into a map.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <algorithm>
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
struct Transform_1408DEC30
{
    float x, y, z, w, aRest[20];

    Transform_1408DEC30();   // 0x00000001407CDED0
    // iblis: differs the constructor of the transform, under the type's name in this unit
};
template<> entt::internal::meta_type_node* entt::internal::meta_node<Transform_1408DEC30>::resolve() noexcept;   // 0x0000000140818380
// iblis: differs EnTT's own name for it
// EnTT's meta_handle as this unit makes it: its constructor stands out of line here.
struct Handle_1408DEC30
{
    char aData[sizeof(entt::meta_handle)];

    Handle_1408DEC30(Transform_1408DEC30& tValue);   // 0x000000014083F7E0
    Handle_1408DEC30(const Handle_1408DEC30& tOther);
    __forceinline ~Handle_1408DEC30() {}
};
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
    if (!pNode->bIsNil && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}
struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0
struct Transforms_1408DEC30
{
    Transform_1408DEC30 aTransforms[3];
};
struct Pair_1408DEC30 { unsigned int nKey; const Transforms_1408DEC30& tValue; };
struct MapNode_1408DEC30;
struct MapNodeBase_1408DEC30
{
    MapNode_1408DEC30* pParent;                     // 0x00
    MapNode_1408DEC30* pLeft;                       // 0x08
    MapNode_1408DEC30* pRight;                      // 0x10
    bool bBlack;                            // 0x18
};
struct MapNode_1408DEC30 : MapNodeBase_1408DEC30
{
    unsigned int nKey;                      // 0x20
    Transforms_1408DEC30 tValue;                    // 0x24
};
// A sorted map; its header stands for the end.
struct Map_1408DEC30
{
    MapNode_1408DEC30* pRoot;                       // 0x00
    MapNode_1408DEC30* pLeftmost;                   // 0x08
    MapNode_1408DEC30* pRightmost;                  // 0x10
    unsigned char unk0x18[8];
    unsigned long long nCount;              // 0x20

    __forceinline void Insert2(const Pair_1408DEC30& t) { Insert(t.nKey, t.tValue); }
    // Adds an entry unless the key is there.
    __forceinline void Insert(unsigned int nNewKey, const Transforms_1408DEC30& tValue)
    {
        IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
        void* (*const pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        MapNode_1408DEC30* const pNew = static_cast<MapNode_1408DEC30*>(pfnAllocate(pAllocator, sizeof(MapNode_1408DEC30), 0x10));
        pNew->nKey = nNewKey;
        pNew->tValue = tValue;

        MapNode_1408DEC30* pParent = reinterpret_cast<MapNode_1408DEC30*>(this);
        MapNode_1408DEC30** ppSlot;
        MapNode_1408DEC30* pNode = pRoot;
        if (pNode)
        {
            const unsigned int nKey = nNewKey;
            unsigned int nNodeKey;
            do
            {
                nNodeKey = pNode->nKey;
                pParent = pNode;
                pNode = nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
            } while (pNode);
            if (nKey >= nNodeKey)
            {
                if (nKey <= nNodeKey)
                    goto Exists;
                ppSlot = &pParent->pRight;
                goto Found;
            }
        }
        if (pParent != pLeftmost)
        {
            if (reinterpret_cast<MapNode_1408DEC30*>(sub_00000001400A00B0(reinterpret_cast<TreeNode_1400A00B0*>(pParent)))->nKey >= nNewKey)
                goto Exists;
        }
        ppSlot = &pParent->pLeft;
    Found:
        if (ppSlot)
        {
            ++nCount;
            pNew->pParent = pParent;
            pNew->pLeft = nullptr;
            pNew->pRight = nullptr;
            pNew->bBlack = false;
            if (pParent == reinterpret_cast<MapNode_1408DEC30*>(this))
            {
                pRoot = pNew;
                pLeftmost = pNew;
                pRightmost = pNew;
            }
            else
            {
                *ppSlot = pNew;
                if (pParent == pLeftmost && ppSlot == &pParent->pLeft)
                    pLeftmost = pNew;
                if (pParent == pRightmost && ppSlot == &pParent->pRight)
                    pRightmost = pNew;
            }
            sub_00000001400A60F0(reinterpret_cast<RBNode_1400A60F0**>(this), reinterpret_cast<RBNode_1400A60F0*>(pNew));
            return;
        }
    Exists:
        sub_0000000140B3AC60()->Free(pNew);
    }
};
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1408DEC30;
struct JsonIterator_1408DEC30;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1408DEC30 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1408DEC30 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_140675930* Begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* End() const { return Begin() + nSize; }
    const JsonValue_140675930& operator[](unsigned int n) const { return Begin()[n]; }
    bool IsUint() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 6) & 1; }
    unsigned int GetUint() const { return nSize; }
};
struct JsonMember_1408DEC30
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_1408DEC30
{
    const JsonMember_1408DEC30* pMember;

    JsonIterator_1408DEC30(const JsonMember_1408DEC30* p) : pMember(p) {}
    const JsonMember_1408DEC30* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1408DEC30 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1408DEC30 JsonValue_140675930::MemberEnd() const { return JsonIterator_1408DEC30(reinterpret_cast<const JsonMember_1408DEC30*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_1408DEC30 FindMember(const char* pName) const { return JsonIterator_1408DEC30(value.FindMember(pName).pMember); }
    JsonIterator_1408DEC30 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(Handle_1408DEC30 instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
// iblis: differs EnTT's meta_handle, seen through the type whose constructor carries an address here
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
__forceinline bool Parse(Object_0000000140755B80& tDocument, const char* pData, unsigned long long nSize)
{
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    return !tDocument.HasParseError();
}
struct ColorShifts_1408DEC30
{
    char aUnknown[0xD0];                    // 0x000
    Transforms_1408DEC30 aEntries[8];               // 0x0D0
    Map_1408DEC30 tCustom;                          // 0x9D0
};
// rapidjson::GenericArray
struct JsonArray_1408DEC30
{
    const JsonValue_140675930& value;

    JsonArray_1408DEC30(const JsonValue_140675930& tValue) : value(tValue) {}
    unsigned int Size() const { return value.Size(); }
    const JsonValue_140675930& operator[](unsigned int n) const { return value[n]; }
};
static __forceinline JsonIterator_1408DEC30 Find(const JsonValue_140675930& t, const char* p) { return JsonIterator_1408DEC30(t.FindMember(p).pMember); }
static __forceinline JsonIterator_1408DEC30 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_1408DEC30(t.value.FindMember(p).pMember); }
static __forceinline void ReadTransform(Transform_1408DEC30& tTo, const JsonObject_140675930& t) { sub_0000000140675930(tTo, entt::resolve<Transform_1408DEC30>(), t); }

static __forceinline void ReadTransforms(Transforms_1408DEC30& tTo, const JsonArray_1408DEC30 tList)
{
    for (unsigned int i = 0; i < std::min(3u, tList.Size()); ++i)
        ReadTransform(tTo.aTransforms[i], JsonObject_140675930(tList[i]));
}

// 0x00000001408DEC30
bool sub_00000001408DEC30(const char* pText, unsigned long long nSize, ColorShifts_1408DEC30* pShifts)
{
    Object_0000000140755B80 tDocument;
    if (!Parse(tDocument, pText, nSize) || !tDocument.tValue.IsObject())
        return false;
    const JsonIterator_1408DEC30 itEntries = Find(tDocument.tValue, "entries");
    if (itEntries != tDocument.tValue.MemberEnd() && itEntries->value.IsArray())
    {
        const JsonArray_1408DEC30 tEntries(itEntries->value);
        for (unsigned int i = 0; i < std::min(8u, tEntries.Size()); ++i)
        {
            Transforms_1408DEC30& tEntry = pShifts->aEntries[i];
            const JsonIterator_1408DEC30 it = Find(JsonObject_140675930(tEntries[i]), "transforms");
            if (it != tEntries[i].MemberEnd() && it->value.IsArray())
                ReadTransforms(tEntry, it->value);
        }
    }
    const JsonIterator_1408DEC30 itCustom = Find(tDocument.tValue, "customColorShiftEntries");
    if (itCustom != tDocument.tValue.MemberEnd() && itCustom->value.IsArray())
    {
        const JsonArray_1408DEC30 tCustoms(itCustom->value);
        for (unsigned int i = 0; i < std::min(8u, tCustoms.Size()); ++i)
        {
            const JsonValue_140675930* pCustom = &tCustoms[i];
            const JsonObject_140675930 tCustom(*pCustom);
            const JsonIterator_1408DEC30 itEntry = Find(tCustom, "entry");
            if (itEntry != tCustom.MemberEnd() && !itEntry->value.IsArray())
            {
                const JsonIterator_1408DEC30 itIndex = Find(tCustom, "colorShiftIndex");
                const unsigned int nIndex = itIndex != tCustom.MemberEnd() ? itIndex->value.GetUint() : 0;
                Transforms_1408DEC30 tTransforms;
                const JsonValue_140675930* pEntry = &itEntry->value;
                const JsonObject_140675930 tEntry(*pEntry);
                const JsonIterator_1408DEC30 it = Find(tEntry, "transforms");
                if (it != JsonObject_140675930(tEntry).MemberEnd() && it->value.IsArray())
                {
                    const JsonArray_1408DEC30 tList(it->value);
                    for (unsigned int j = 0; j < std::min(3u, tList.Size()); ++j)
                        sub_0000000140675930(tTransforms.aTransforms[j], entt::resolve<Transform_1408DEC30>(), JsonObject_140675930(tList[j]));
                }
                pShifts->tCustom.Insert(nIndex, tTransforms);
            }
        }
    }
    return true;
}
