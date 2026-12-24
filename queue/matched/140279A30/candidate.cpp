// RapidJSON (MIT): reads a member as a float, 0 when the object has no such member.
struct JsonValue
{
    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E

    double GetDouble() const;   // 0x00000001400C4D20
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420

// 0x0000000140279A30
float sub_0000000140279A30(JsonObject* pObject, const void* pName)
{
    JsonMember* pIt;
    JsonMember* pFound = *FindMember(pObject, &pIt, pName);
    JsonMember* pEnd = (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
    if (pFound != pEnd)
        return (float)pFound->value.GetDouble();
    return 0.0f;
}
