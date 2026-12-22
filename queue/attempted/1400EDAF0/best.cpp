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

// A member read as a float, 0 when the object has no such member (0x1402C2B20).
inline float GetFloat_1400EDAF0(JsonObject* pObject, const void* pName)
{
    JsonMember* pIt;
    JsonMember* pFound = *sub_0000000140069470(pObject, &pIt, pName);
    JsonMember* pEnd = (JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize;
    if (pFound != pEnd)
        return (float)pFound->value.GetDouble();
    return 0.0f;
}

struct Vector3_1400EDAF0
{
    float x, y, z;
};

struct Reader_1400EDAF0
{
    Vector3_1400EDAF0 ReadVector3(JsonObject* pObject);
};

// Reads {"x", "y", "z"} from a JSON object, each 0 when missing.
// 0x00000001400EDAF0
Vector3_1400EDAF0 Reader_1400EDAF0::ReadVector3(JsonObject* pObject)
{
    Vector3_1400EDAF0 v;
    v.x = GetFloat_1400EDAF0(pObject, "x");
    v.y = GetFloat_1400EDAF0(pObject, "y");
    v.z = GetFloat_1400EDAF0(pObject, "z");
    return v;
}
