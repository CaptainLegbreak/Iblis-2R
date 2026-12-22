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

    double GetDouble() const;   // 0x00000001400DC530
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

// 0x00000001400DC530
__declspec(noinline) double JsonValue::GetDouble() const
{
    if (nFlags & 0x200)
        return n.dDouble;
    if (nFlags & 0x20)
        return n.nInt;
    if (nFlags & 0x40)
        return n.nUint;
    if (nFlags & 0x80)
        return static_cast<double>(n.nInt64);
    return static_cast<double>(n.nUint64);
}

__forceinline It Find(JsonObject* const& pObject, const char* szName, It& tOut)
{
    return It(*FindMember(pObject, &tOut.p, szName));
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }


__forceinline float GetFloat(JsonObject* pObject, const char* szName)
{
    It tFound;
    It tMember = Find(pObject, szName, tFound);
    if (tMember != MemberEnd(pObject))
        return static_cast<float>(tMember->value.GetDouble());
    return 0.0f;
}

struct EntryRef
{
    JsonObject* pObject;
    explicit EntryRef(JsonValue& tValue) : pObject(reinterpret_cast<JsonObject*>(&tValue)) {}
};
struct Quaternion
{
    float x, y, z, w;
};
extern const Quaternion g_000000014165AB78;   // 0x000000014165AB78

// Reads the entry "orientation" as a quaternion; false, with the default one, when there is none.
// 0x00000001407C8C20
bool sub_00000001407C8C20(JsonObject** ppObject, JsonMember* pMember, Quaternion* pOut)
{
    It tEntry = It(*FindMember(*ppObject, &pMember, "orientation"));
    if (!(tEntry == MemberEnd(*ppObject)))
    {
        JsonObject* pEntry = reinterpret_cast<JsonObject*>(&tEntry->value);
        pOut->x = GetFloat(pEntry, "x");
        pOut->y = GetFloat(pEntry, "y");
        pOut->z = GetFloat(pEntry, "z");
        pOut->w = GetFloat(pEntry, "w");
        return true;
    }
    *pOut = g_000000014165AB78;
    return false;
}
