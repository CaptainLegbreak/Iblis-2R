// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union
    {
        union
        {
            int nInt;
            unsigned int nUint;
            double dDouble;
            long long nInt64;
            unsigned long long nUint64;
        } n;                                // 0x00
        char aShort[14];
        struct
        {
            unsigned long long nLength;
            unsigned long long nPointer;    // 0x08: the text in the low 48 bits
        };
        struct
        {
            unsigned short aPad[7];
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
    bool GetBool() const { return nFlags == 10; }
    const char* GetString() const { return (nFlags & 0x1000) ? aShort : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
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

// The iterator over an object's members.
struct It
{
    JsonMember* p;
    It() {}
    explicit It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(It o) const { return p != o.p; }
    bool operator==(const It& o) const { return p == o.p; }
    JsonMember* operator->() const { return p; }
};
__forceinline It Find(JsonObject* const& pObject, const char* szName, It& tOut)
{
    return It(*FindMember(pObject, &tOut.p, szName));
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }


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
        It tMember = Find(*ppObject, "yawMotion", tFound);
        if (!(tMember == MemberEnd(*ppObject)))
        {
            tValue.pValue = &tMember->value;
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
