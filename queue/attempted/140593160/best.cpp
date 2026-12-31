// iblis: std:c++17
#include <iso646.h>
// Inserts a byte key into a red-black tree set unless it is already there; returns the node holding the key and
// whether it was inserted.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Both defined here (static, not inlined) so the compiler knows which registers they keep, as LTCG did.
// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400A60F0
{
    RBNode_1400A60F0* pParent;      // 0x00
    RBNode_1400A60F0* pLeft;        // 0x08
    RBNode_1400A60F0* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// 0x00000001400A60F0
static __declspec(noinline) void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400A60F0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400A60F0* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400A60F0(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400A60F0* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400A60F0(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}

struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};

// Steps a tree iterator back to the previous node.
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


#include <new>
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsString() const { return (nFlags >> 10) & 1; }
    __forceinline const char* GetString() const
    {
        return (nFlags & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull);
    }
    __forceinline bool IsInt() const { return (nFlags >> 5) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
// FNV-1a over the lower-case text.
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
struct NameHash
{
    unsigned int nHash;                         // 0x00

    __forceinline explicit NameHash(const char* szText)
    {
        if (*szText)
            nHash = sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193);
        else
            nHash = 0x811C9DC5;
    }
};
__forceinline unsigned int HashLower(const char* szText) { return NameHash(szText).nHash; }
static __forceinline void ReadName(JsonObject* pObject, const char* szName, unsigned int& nHash)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)) && t->value.IsString())
        nHash = HashLower(t->value.GetString());
}
static __forceinline void ReadNameAt(JsonObject* pObject, const char* szName, unsigned int& nHash, It& tOut)
{
    It t = FindAt(pObject, szName, tOut);
    if (!(t == MemberEnd(pObject)) && t->value.IsString())
        nHash = HashLower(t->value.GetString());
}
double sub_00000001400C4D20(const JsonValue* pValue);   // 0x00000001400C4D20
static __forceinline void ReadFloat(JsonObject* pObject, const char* szName, float& fValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        fValue = (float)sub_00000001400C4D20(&t->value);
}
static __forceinline void ReadFloatAt(JsonObject* pObject, const char* szName, float& fValue, It& tOut)
{
    It t = FindAt(pObject, szName, tOut);
    if (!(t == MemberEnd(pObject)))
        fValue = (float)sub_00000001400C4D20(&t->value);
}
// How the aim layer blends while a control mode is on.
struct Blend_140593160
{
    unsigned int nAimLayer = 0x811C9DC5;    // 0x00
    float fBlendInTime = 0.25f;             // 0x04
    float fBlendOutTime = 0.25f;            // 0x08
};
struct Pair_140593160
{
    unsigned int nMode;                     // 0x00
    Blend_140593160 tBlend;                 // 0x04
    Pair_140593160(unsigned int n, const Blend_140593160& t) : nMode(n), tBlend(t) {}
};
struct Node_140593160
{
    Node_140593160* pParent;                // 0x00
    Node_140593160* pLeft;                  // 0x08
    Node_140593160* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    Pair_140593160 tValue;                  // 0x20
};
struct InsertResult_140593160
{
    Node_140593160* pNode;
    bool bInserted;
};
struct Map_140593160
{
    Node_140593160* pRoot;                  // 0x00
    Node_140593160* pLeftmost;              // 0x08
    Node_140593160* pRightmost;             // 0x10
    unsigned long long nUnknown18;
    unsigned long long nCount;              // 0x20

    __forceinline InsertResult_140593160 Emplace(const unsigned int& nMode, const Blend_140593160& tBlend);
};
struct Component_140593160
{
    unsigned int nAimLayer;                 // 0x00
    float fBlendInTime;                     // 0x04
    float fBlendOutTime;                    // 0x08
    Map_140593160 tOverrides;               // 0x10
};
struct Tree_140510DA0;
void sub_0000000140510DA0(Tree_140510DA0* pTree);   // 0x0000000140510DA0
struct ObjectRef
{
    JsonObject* pObject;                    // 0x00

    __forceinline ObjectRef(const ObjectRef& t) : pObject(t.pObject) {}
};
__declspec(noalias) Component_140593160* sub_0000000140594B20(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject);   // 0x0000000140594B20
// iblis: differs the same function under the types this unit names
typedef Map_140593160 Tree; typedef Node_140593160 Node; typedef unsigned int Key;
inline bool Less(const Key& a, const Key& b) { return a < b; }
__forceinline Node** FindLink(Tree* pTree, const Key& tKey, Node*& pParentOut, Node*& pFound)
{
    Node* pParent = (Node*)pTree;
    Node* pAt = pTree->pRoot;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->tValue.nMode);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    pParentOut = pParent;
    if (bLess)
    {
        if (pParent == pTree->pLeftmost)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        Node* const pBefore = (Node*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->tValue.nMode, tKey))
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    if (Less(pParent->tValue.nMode, tKey))
    {
        pFound = pParent;
        return &pParent->pRight;
    }
    pFound = pParent;
    return nullptr;
}
__forceinline Node* InsertAt(Tree* pTree, Node** ppLink, Node* pParent, Node* pNew)
{
        ++pTree->nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (Node*)pTree)
        {
            pTree->pRoot = pNew;
            pTree->pLeftmost = pNew;
            pTree->pRightmost = pNew;
        }
        else
        {
            *ppLink = pNew;
            if (pParent == pTree->pLeftmost and ppLink == &pParent->pLeft)
                pTree->pLeftmost = pNew;
            if (pParent == pTree->pRightmost and ppLink == &pParent->pRight)
                pTree->pRightmost = pNew;
        }
        sub_00000001400A60F0((RBNode_1400A60F0**)pTree, (RBNode_1400A60F0*)pNew);
        return pNew;
}
InsertResult_140593160 Map_140593160::Emplace(const unsigned int& nMode, const Blend_140593160& tBlend)
{
    Node* const pNew = (Node*)sub_0000000140B3AC60()->Allocate(sizeof(Node), 0x10);
    new (&pNew->tValue) Pair_140593160(nMode, tBlend);
    Node* pParent;
    Node* pFound;
    Node** const ppLink = FindLink(this, pNew->tValue.nMode, pParent, pFound);
    InsertResult_140593160 r; if (ppLink) { r.pNode = InsertAt(this, ppLink, pParent, pNew); r.bInserted = true; return r; } sub_0000000140B3AC60()->Free(pNew); r.pNode = pFound; r.bInserted = false; return r;
}
static __forceinline It MemberEnd(const ObjectRef& t) { return It(reinterpret_cast<JsonMember*>(t.pObject->nMembers & 0xFFFFFFFFFFFFull) + t.pObject->nSize); }
static __forceinline It MemberEnd2(const ObjectRef& t) { JsonObject* const p = t.pObject; const unsigned int n = p->nSize; return It(reinterpret_cast<JsonMember*>(p->nMembers & 0xFFFFFFFFFFFFull) + n); }
static __forceinline It MemberEnd3(JsonObject* p) { const unsigned int n = p->nSize; return It(reinterpret_cast<JsonMember*>(p->nMembers & 0xFFFFFFFFFFFFull) + n); }
static __forceinline It MemberEnd4(JsonObject* const& p) { return It(reinterpret_cast<JsonMember*>(p->nMembers & 0xFFFFFFFFFFFFull) + p->nSize); }
static __forceinline It MemberEnd6(JsonObject* p) { return It(reinterpret_cast<JsonMember*>(reinterpret_cast<JsonValue*>(p)->Begin()) + p->nSize); }
static __forceinline It MemberEnd5(const ObjectRef t) { return It(reinterpret_cast<JsonMember*>(t.pObject->nMembers & 0xFFFFFFFFFFFFull) + t.pObject->nSize); }
inline unsigned int Hash2(const char* szText) { if (not *szText) return 0x811C9DC5; return sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193); }
inline unsigned int Hash3(const char* szText) { unsigned int n = 0x811C9DC5; if (*szText) n = sub_00000001400C5D90(szText + 1, (n ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193); return n; }
__forceinline void ReadHash(const ObjectRef& tObject, const char* szName, unsigned int& nHash)
{
    It t = Find(tObject.pObject, szName);
    if (!(t == MemberEnd(tObject.pObject)))
        nHash = HashLower(t->value.GetString());
}
__forceinline void ReadFloat(const ObjectRef& tObject, const char* szName, float& fValue)
{
    It t = Find(tObject.pObject, szName);
    if (!(t == MemberEnd(tObject.pObject)))
        fValue = (float)sub_00000001400C4D20(&t->value);
}
__forceinline void ReadMode(JsonObject* pObject, const char* szName, unsigned int& nMode)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        nMode = t->value.nInt;
}
__forceinline It Find2(const ObjectRef& tObject, const char* szName) { return Find(tObject.pObject, szName); }
__forceinline Component_140593160* MakeComponent(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject)
{
    ObjectRef tCopy(tObject);
    return sub_0000000140594B20(pRegistry, nEntity, pType, tCopy);
}
// 0x0000000140593160
void sub_0000000140593160(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject)
{
    Component_140593160* const pComponent = MakeComponent(pRegistry, nEntity, pType, tObject);
    It t = Find(tObject.pObject, "controlOverrides");
    if (!(t == MemberEnd(tObject)))
    {
        const JsonValue& tList = t.p->value;
        sub_0000000140510DA0(reinterpret_cast<Tree_140510DA0*>(&pComponent->tOverrides));
        for (JsonValue* p = tList.Begin(), *pEnd = tList.End(); p != pEnd; ++p)
        {
            JsonObject* const pOverride = reinterpret_cast<JsonObject*>(p);
            unsigned int nMode;
            Blend_140593160 tBlend;
            ReadMode(pOverride, "mode", nMode);
            ReadName(pOverride, "aimLayerName", tBlend.nAimLayer);
            ReadFloat(pOverride, "blendInTime", tBlend.fBlendInTime);
            ReadFloat(pOverride, "blendOutTime", tBlend.fBlendOutTime);
            pComponent->tOverrides.Emplace(nMode, tBlend);
        }
    }
    { It t2 = Find(tObject.pObject, "aimLayerName"); if (!(t2 == MemberEnd(tObject.pObject))) pComponent->nAimLayer = HashLower(t2->value.GetString()); }
    ReadFloat(tObject, "blendInTime", pComponent->fBlendInTime);
    ReadFloat(tObject, "blendOutTime", pComponent->fBlendOutTime);
}
