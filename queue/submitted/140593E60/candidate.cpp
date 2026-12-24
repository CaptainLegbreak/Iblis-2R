// iblis: std:c++17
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
static __forceinline int ReadInt(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return 0;
    return t->value.IsInt() ? t->value.nInt : 0;
}
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return t->value.nFlags == 10;
    return false;
}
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
static __forceinline void ReadFlag(JsonObject* pObject, const char* szName, bool& bValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        bValue = t->value.nFlags == 10;
}

// A layer of an animation that equipment is shown in.
struct EquipmentLayer
{
    unsigned int nLayer = 0x811C9DC5;       // 0x00
    unsigned int nAnimationState = 0x811C9DC5;   // 0x04
    float fWeight = 1.0f;                   // 0x08
    bool bUseBlendOverride = false;         // 0x0C
    bool b0D = false;                       // 0x0D
};
struct Array_1401254E0;
void sub_00000001401254E0(Array_1401254E0* pThis, unsigned long long nRequired);   // 0x00000001401254E0
struct EquipmentLayers
{
    EquipmentLayer* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired) { sub_00000001401254E0(reinterpret_cast<Array_1401254E0*>(this), nRequired); }
    __forceinline void PushBack(const EquipmentLayer& tValue)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        pData[nSize] = tValue;
        ++nSize;
    }
};
struct ObjectRef
{
    JsonObject* pObject;                    // 0x00

    __forceinline ObjectRef(const ObjectRef& t) : pObject(t.pObject) {}
};
EquipmentLayers* sub_0000000140594D40(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject);   // 0x0000000140594D40
// iblis: differs the same function under the types this unit names

__forceinline EquipmentLayers* MakeComponent(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject)
{
    ObjectRef tCopy(tObject);
    return sub_0000000140594D40(pRegistry, nEntity, pType, tCopy);
}

// Makes the component from its entry and reads the layers that equipment is shown in.
// 0x0000000140593E60
void sub_0000000140593E60(void* pRegistry, unsigned int nEntity, void* pType, const ObjectRef& tObject)
{
    // non-original: one slot for the object's copy and then the found member, as the original has it
    It tOut(reinterpret_cast<JsonMember*>(tObject.pObject));
    EquipmentLayers* const pComponent = sub_0000000140594D40(pRegistry, nEntity, pType, reinterpret_cast<const ObjectRef&>(tOut));
    It t = FindAt(tObject.pObject, "equipmentLayers", tOut);
    if (!(t == MemberEnd(tObject.pObject)))
    {
        const JsonValue& tLayers = t.p->value;
        pComponent->Reserve(*reinterpret_cast<const unsigned int*>(&tLayers));
        for (JsonValue* p = tLayers.Begin(), *pEnd = tLayers.End(); p != pEnd; ++p)
        {
            JsonObject* const pLayer = reinterpret_cast<JsonObject*>(p);
            EquipmentLayer tLayer;
            ReadNameAt(pLayer, "layerName", tLayer.nLayer, tOut);
            ReadName(pLayer, "animationStateName", tLayer.nAnimationState);
            ReadFlag(pLayer, "useBlendOverride", tLayer.bUseBlendOverride);
            pComponent->PushBack(tLayer);
        }
    }
}
