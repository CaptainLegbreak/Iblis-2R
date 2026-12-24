// RapidJSON (MIT) value layout, as in 0x140279A30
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

// The member iterator that a lookup fills.
struct JsonIterator_1400D6200
{
    JsonMember* pMember;
};
// A member read as a float, 0 when the object has no such member (0x140279A30).
inline float GetFloat_1400D6200(JsonObject* pObject, JsonIterator_1400D6200& tIt, const void* pName)
{
    struct W { JsonMember* v; } w; w.v = *FindMember(pObject, &tIt.pMember, pName);
    JsonMember* pEnd = (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
    if (w.v != pEnd)
        return (float)w.v->value.GetDouble();
    return 0.0f;
}

struct Vector3_1400D6200
{
    float x, y, z;
};

// Reads {"x", "y", "z"} from a JSON object, each 0 when missing. The reader object that comes first is never used.
// 0x00000001400D6200
Vector3_1400D6200* sub_00000001400D6200(JsonIterator_1400D6200 tUnused, Vector3_1400D6200* pResult, JsonObject* pObject)
{
    JsonIterator_1400D6200& tIt = tUnused;
    pResult->x = GetFloat_1400D6200(pObject, tIt, "x");
    pResult->y = GetFloat_1400D6200(pObject, tIt, "y");
    pResult->z = GetFloat_1400D6200(pObject, tIt, "z");
    return pResult;
}
