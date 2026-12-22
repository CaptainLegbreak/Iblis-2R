// RapidJSON (MIT) value layout, as in 0x1402C2B20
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

    double GetDouble() const;   // 0x00000001400DC530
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

JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470

// The member iterator that a lookup fills.
// The member iterator that a lookup fills.
struct JsonIterator_1407C8DD0
{
    JsonMember* pMember;
};
// A member read as a float, 0 when the object has no such member (0x1402C2B20).
inline float GetFloat_1407C8DD0(JsonObject* pObject, JsonIterator_1407C8DD0& tIt, const void* pName)
{
    struct W { JsonMember* v; } w; w.v = *sub_0000000140069470(pObject, &tIt.pMember, pName);
    JsonMember* pEnd = (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
    if (w.v != pEnd)
        return (float)w.v->value.GetDouble();
    return 0.0f;
}

struct Vector3_1407C8DD0
{
    float x, y, z;
};

extern const Vector3_1407C8DD0 g_000000014165AB68;   // 0x000000014165AB68

// Reads the named member as {"x", "y", "z"} into the vector and returns true; when there is no such member, returns
// false and zeroes the vector unless told to keep it.
// 0x00000001407C8DD0
bool sub_00000001407C8DD0(JsonObject** ppObject, const char* szName, Vector3_1407C8DD0* pResult, int bKeep)
{
    JsonIterator_1407C8DD0 tIt;
    JsonMember* pFound;
    JsonMember* pMember = *sub_0000000140069470(*ppObject, &pFound, szName);
    JsonObject* pObject = *ppObject;
    if (pMember != (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize)
    {
        struct WV { JsonObject* v; } tValue;
        tValue.v = (JsonObject*)&pMember->value;
        JsonObject* pValue = tValue.v;
        pResult->x = GetFloat_1407C8DD0(pValue, tIt, "x");
        pResult->y = GetFloat_1407C8DD0(pValue, tIt, "y");
        pResult->z = GetFloat_1407C8DD0(pValue, tIt, "z");
        return true;
    }
    if (!bKeep)
    {
        *pResult = g_000000014165AB68;
    }
    return false;
}
