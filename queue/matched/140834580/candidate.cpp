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

__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }


struct EntryRef
{
    JsonObject* pObject;
    explicit EntryRef(JsonValue& tValue) : pObject(reinterpret_cast<JsonObject*>(&tValue)) {}
};
__forceinline float GetFloat(JsonObject* pObject, const char* szName)
{
    struct { JsonMember* p; unsigned long long n; } tSlot;
    It tMember = It(*FindMember(pObject, &tSlot.p, szName));
    if (!(tMember == MemberEnd(pObject)))
        return static_cast<float>(tMember->value.GetDouble());
    return 0.0f;
}
#include <xmmintrin.h>
extern const __m128 g_000000014165B8F0;   // 0x000000014165B8F0

// Reads the entry called szName as a vector; false, with the default one, when there is none.
// 0x0000000140834580
bool sub_0000000140834580(JsonObject* const& pObject, const char* szName, __m128* pOut)
{
    JsonMember* pMember;
    It tEntry = It(*FindMember(pObject, &pMember, szName));
    if (!(tEntry == MemberEnd(pObject)))
    {
        JsonObject* pEntry = reinterpret_cast<JsonObject*>(&tEntry->value);
        float x = GetFloat(pEntry, "x");
        float y = GetFloat(pEntry, "y");
        float z = GetFloat(pEntry, "z");
        float w = GetFloat(pEntry, "z");
        __m128 v; v.m128_f32[0] = x; v.m128_f32[1] = y; v.m128_f32[2] = z; v.m128_f32[3] = w;
        _mm_storeu_ps(reinterpret_cast<float*>(pOut), v);
        return true;
    }
    _mm_storeu_ps(reinterpret_cast<float*>(pOut), g_000000014165B8F0);
    return false;
}
