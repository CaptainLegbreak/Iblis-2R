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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Transform_140950560
{
    float x, y, z, w, aRest[20];

    Transform_140950560();   // 0x000000014083F030
    // iblis: differs the constructor of the transform, under the type's name in this unit
};
template<> entt::internal::meta_type_node* entt::internal::meta_node<Transform_140950560>::resolve() noexcept;   // 0x0000000140889720
// iblis: differs EnTT's own name for it
// EnTT's meta_handle as this unit makes it: its constructor stands out of line here.
struct Handle_140950560
{
    char aData[sizeof(entt::meta_handle)];

    Handle_140950560(Transform_140950560& tValue);   // 0x00000001408B0BE0
    Handle_140950560(const Handle_140950560& tOther);
    __forceinline ~Handle_140950560() {}
};
struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x00000001400B0EC0
static __declspec(noinline) TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode)
{
    TreeNode_1400B0EC0* pResult;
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
struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
struct Transforms_140950560
{
    Transform_140950560 aTransforms[3];
};
struct Pair_140950560 { unsigned int nKey; const Transforms_140950560& tValue; };
struct MapNode_140950560;
struct MapNodeBase_140950560
{
    MapNode_140950560* pParent;                     // 0x00
    MapNode_140950560* pLeft;                       // 0x08
    MapNode_140950560* pRight;                      // 0x10
    bool bBlack;                            // 0x18
};
struct MapNode_140950560 : MapNodeBase_140950560
{
    unsigned int nKey;                      // 0x20
    Transforms_140950560 tValue;                    // 0x24
};
// A sorted map; its header stands for the end.
struct Map_140950560
{
    MapNode_140950560* pRoot;                       // 0x00
    MapNode_140950560* pLeftmost;                   // 0x08
    MapNode_140950560* pRightmost;                  // 0x10
    unsigned char unk0x18[8];
    unsigned long long nCount;              // 0x20

    __forceinline void Insert2(const Pair_140950560& t) { Insert(t.nKey, t.tValue); }
    // Adds an entry unless the key is there.
    __forceinline void Insert(unsigned int nNewKey, const Transforms_140950560& tValue)
    {
        IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
        void* (*const pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        MapNode_140950560* const pNew = static_cast<MapNode_140950560*>(pfnAllocate(pAllocator, sizeof(MapNode_140950560), 0x10));
        pNew->nKey = nNewKey;
        pNew->tValue = tValue;

        MapNode_140950560* pParent = reinterpret_cast<MapNode_140950560*>(this);
        MapNode_140950560** ppSlot;
        MapNode_140950560* pNode = pRoot;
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
            if (reinterpret_cast<MapNode_140950560*>(sub_00000001400B0EC0(reinterpret_cast<TreeNode_1400B0EC0*>(pParent)))->nKey >= nNewKey)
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
            if (pParent == reinterpret_cast<MapNode_140950560*>(this))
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
            sub_00000001400BD060(reinterpret_cast<RBNode_1400BD060**>(this), reinterpret_cast<RBNode_1400BD060*>(pNew));
            return;
        }
    Exists:
        sub_0000000140BB4BD0()->Free(pNew);
    }
};
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140950560;
struct JsonIterator_140950560;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140950560 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140950560 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    unsigned int Size() const { return nSize; }
    const JsonValue_1406E5560* Begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* End() const { return Begin() + nSize; }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return Begin()[static_cast<unsigned long long>(n)]; }
    bool IsUint() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 6) & 1; }
    unsigned int GetUint() const { return nSize; }
};
struct JsonMember_140950560
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140950560
{
    const JsonMember_140950560* pMember;

    JsonIterator_140950560(const JsonMember_140950560* p) : pMember(p) {}
    const JsonMember_140950560* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140950560 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140950560 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140950560(reinterpret_cast<const JsonMember_140950560*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140950560 FindMember(const char* pName) const { return JsonIterator_140950560(value.FindMember(pName).pMember); }
    JsonIterator_140950560 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(Handle_140950560 instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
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
struct ColorShifts_140950560
{
    char aUnknown[0xD0];                    // 0x000
    Transforms_140950560 aEntries[8];               // 0x0D0
    Map_140950560 tCustom;                          // 0x9D0
};
// rapidjson::GenericArray
struct JsonArray_140950560
{
    const JsonValue_1406E5560& value;

    JsonArray_140950560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    unsigned int Size() const { return value.Size(); }
    const JsonValue_1406E5560& operator[](unsigned int n) const { return value[n]; }
};
static __forceinline JsonIterator_140950560 Find(const JsonValue_1406E5560& t, const char* p) { return JsonIterator_140950560(t.FindMember(p).pMember); }
static __forceinline JsonIterator_140950560 Find(const JsonObject_1406E5560& t, const char* p) { return JsonIterator_140950560(t.value.FindMember(p).pMember); }
static __forceinline JsonObject_1406E5560 GetObject(const JsonValue_1406E5560& t) { return JsonObject_1406E5560(t); }
static __forceinline JsonObject_1406E5560 GetObject(const JsonArray_140950560& t, unsigned int i) { return JsonObject_1406E5560(t[i]); }
static __forceinline void ReadTransform2(Transform_140950560& tTo, const JsonObject_1406E5560 t) { sub_00000001406E5560(tTo, entt::resolve<Transform_140950560>(), t); }

static __forceinline void RL4(Transforms_140950560& tTo, const JsonArray_140950560 tList)
{
    for (unsigned int i = 0; i < std::min(3u, tList.Size()); ++i)
        ReadTransform2(tTo.aTransforms[i], JsonObject_1406E5560(tList[i]));
}
struct JsonIterX_140950560 { const JsonValue_1406E5560* p; JsonIterX_140950560(const JsonValue_1406E5560* q) : p(q) {} JsonIterX_140950560(const JsonIterX_140950560& t) : p(t.p) {} };

// 0x0000000140950560
bool sub_0000000140950560(const char* pText, unsigned long long nSize, ColorShifts_140950560* pShifts)
{
    Object_00000001407C68F0 tDocument;
    if (!sub_00000001407C8A30(&tDocument, (void*)pText, (void*)nSize, (void*)"unknown file") || !tDocument.tValue.IsObject())
        return false;
    const JsonIterator_140950560 itEntries = Find(tDocument.tValue, "entries");
    if (itEntries != tDocument.tValue.MemberEnd() && itEntries->value.IsArray())
    {
        const JsonArray_140950560 tEntries(itEntries->value);
        for (unsigned int i = 0; i < std::min(8u, tEntries.Size()); ++i)
        {
            Transforms_140950560& tEntry = pShifts->aEntries[i];
#define TO tEntry.aTransforms
            const JsonIterator_140950560 it = Find(JsonObject_1406E5560(tEntries[i]), "transforms");
            if (it != tEntries[i].MemberEnd() && it->value.IsArray())
            RL4(tEntry, it->value);
        }
    }
    const JsonIterator_140950560 itCustom = Find(tDocument.tValue, "customColorShiftEntries");
    if (itCustom != tDocument.tValue.MemberEnd() && itCustom->value.IsArray())
    {
        const JsonArray_140950560 tCustoms(itCustom->value);
        for (unsigned int i = 0; i < std::min(8u, tCustoms.Size()); ++i)
        {
            const JsonValue_1406E5560* pCustom = &tCustoms[i]; const JsonObject_1406E5560 tCustom(*pCustom);
            const JsonIterator_140950560 itEntry = Find(tCustom, "entry");
            if (itEntry != tCustom.MemberEnd() && !itEntry->value.IsArray())
            {
                const JsonIterator_140950560 itIndex = Find(tCustom, "colorShiftIndex");
                const unsigned int nIndex = itIndex != tCustom.MemberEnd() && itIndex->value.IsUint() ? itIndex->value.GetUint() : 0;
                Transforms_140950560 tTransforms;
                const JsonValue_1406E5560* pEntry = &itEntry->value; const JsonObject_1406E5560 tEntry(*pEntry);
                const JsonIterator_140950560 it = Find(tEntry, "transforms");
                if (it != JsonObject_1406E5560(tEntry).MemberEnd() && it->value.IsArray())
                {
                        const JsonArray_140950560 tList(it->value);
                        for (unsigned int j = 0; j < std::min(3u, tList.Size()); ++j)
                            ReadTransform2(tTransforms.aTransforms[j], JsonObject_1406E5560(tList[j]));
                    }
                pShifts->tCustom.Insert(nIndex, tTransforms);
            }
        }
    }
    return true;
}
