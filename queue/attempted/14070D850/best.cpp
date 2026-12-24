// iblis: std:c++17
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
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
static __forceinline It Find(JsonObject* const& pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
struct ValueRef
{
    JsonValue* pValue;
};
struct ObjectRef
{
    JsonObject* pObject;
};
struct Property_14070D850
{
    float fValue;                           // 0x00
    char aUnk04[0x14];
};
struct Transform_14070D850
{
    Property_14070D850 aProperties[4];      // 0x00
};
Transform_14070D850* sub_000000014070E840(void* pFirst, void* pSecond, void* pThird, ObjectRef* pObject);   // 0x000000014070E840
void sub_000000014070D720(Property_14070D850* pProperty, ValueRef* pValue);   // 0x000000014070D720

// Makes the object from the entry and reads its four properties, the first three from degrees.
// 0x000000014070D850
void sub_000000014070D850(void* pFirst, void* pSecond, void* pThird, JsonObject** ppObject)
{
    ObjectRef tObject = { *ppObject };
    It& tFound = reinterpret_cast<It&>(tObject);
    ValueRef& tValue = reinterpret_cast<ValueRef&>(tObject);
    Transform_14070D850* pTransform = sub_000000014070E840(pFirst, pSecond, pThird, &tObject);
    {
        const It& tMember = *reinterpret_cast<It*>(FindMember(*ppObject, &tFound.p, "yawMotion"));
        JsonMember* const& pMember = tMember.p;
        struct Ref { JsonObject* p; } tRef;
        tRef.p = *ppObject;
        if (MemberEnd(tRef.p).p != pMember)
        {
            tValue.pValue = &pMember->value;
            sub_000000014070D720(&pTransform->aProperties[0], &tValue);
            pTransform->aProperties[0].fValue = pTransform->aProperties[0].fValue * 3.14159265f / 180.0f;
        }
    }
    {
        It tMember = Find(*ppObject, "pitchMotion", tFound);
        if (!(tMember == MemberEnd(*ppObject)))
        {
            tValue.pValue = &tMember->value;
            sub_000000014070D720(&pTransform->aProperties[1], &tValue);
            pTransform->aProperties[1].fValue = pTransform->aProperties[1].fValue * 3.14159265f / 180.0f;
        }
    }
    {
        It tMember = Find(*ppObject, "rollMotion", tFound);
        if (!(tMember == MemberEnd(*ppObject)))
        {
            tValue.pValue = &tMember->value;
            sub_000000014070D720(&pTransform->aProperties[2], &tValue);
            pTransform->aProperties[2].fValue = pTransform->aProperties[2].fValue * 3.14159265f / 180.0f;
        }
    }
    {
        It tMember = Find(*ppObject, "heightMotion", tFound);
        if (!(tMember == MemberEnd(*ppObject)))
        {
            tValue.pValue = &tMember->value;
            sub_000000014070D720(&pTransform->aProperties[3], &tValue);
        }
    }
}
