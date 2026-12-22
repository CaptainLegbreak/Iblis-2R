#include <xmmintrin.h>
#include <string.h>
// Reads a "value" member with x, y, z and w into a vector; false (and zeros) when the object has none.
struct JsonValue
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08: a pointer in the low 48 bits

    double GetDouble() const;   // 0x00000001400DC530
};
struct JsonMember
{
    JsonValue tName;                        // 0x00
    JsonValue tValue;                       // 0x10
};
struct JsonObject : JsonValue
{
    __forceinline JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    __forceinline JsonMember* MemberEnd() const { return GetMembers() + nCount; }
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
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
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nCount); }
struct Vector4_14097E480
{
    float a[4];
};
struct EntryRef
{
    JsonObject* pObject;

    __forceinline explicit EntryRef(JsonValue& tValue) : pObject((JsonObject*)&tValue) {}
};
static __forceinline void ReadFloat(JsonObject* pObject, char* pStorage, const char* szName, float& fOut)
{
    const It pMember = *(It*)FindMember(pObject, (JsonMember**)pStorage, szName);
    if (pMember != MemberEnd(pObject))
        fOut = (float)pMember->tValue.GetDouble();
    else
        fOut = 0.0f;
}

struct Output_14097E480
{
    Vector4_14097E480* p;

    __forceinline explicit Output_14097E480(Vector4_14097E480* p_) : p(p_) {}
};

// 0x000000014097E480
bool sub_000000014097E480(JsonObject* pObject, void* pUnused, Vector4_14097E480* pOut)
{
    const EntryRef tObject(*pObject);
    alignas(8) char aFound[8];
    alignas(8) char aX[8];
    alignas(8) char aY[8];
    alignas(8) char aZ[8];
    alignas(8) char aW[8];
    const It& tMember = *(const It*)FindMember(tObject.pObject, (JsonMember**)aFound, "value");
    Vector4_14097E480 tResult;
    bool bFound;
    if (tMember != MemberEnd(tObject.pObject))
    {
        const EntryRef tEntry(tMember.p->tValue);
        float aVector[4];
        ReadFloat(tEntry.pObject, aX, "x", aVector[0]);
        ReadFloat(tEntry.pObject, aY, "y", aVector[1]);
        ReadFloat(tEntry.pObject, aZ, "z", aVector[2]);
        ReadFloat(tEntry.pObject, aW, "w", aVector[3]);
        _mm_storeu_ps(tResult.a, _mm_loadu_ps(aVector));
        bFound = true;
    }
    else
    {
        tResult = Vector4_14097E480();
        bFound = false;
    }
    *pOut = tResult;
    return bFound;
}
