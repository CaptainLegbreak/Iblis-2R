// iblis: std:c++17
#include <emmintrin.h>
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    double GetDouble() const;   // 0x00000001400C4D20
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
    alignas(8) char aOut[8];
    return It(*reinterpret_cast<It*>(FindMember(pObject, reinterpret_cast<JsonMember**>(aOut), szName)));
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
struct Vector4_14090B8E0
{
    float a[4];
};
__forceinline void ReadFloatTo(JsonObject* pObject, char* pStorage, const char* szName, float& fOut)
{
    const It t(*reinterpret_cast<It*>(FindMember(pObject, reinterpret_cast<JsonMember**>(pStorage), szName)));
    if (t != MemberEnd(pObject))
        fOut = static_cast<float>(t->value.GetDouble());
    else
        fOut = 0.0f;
}

struct EntryRef
{
    JsonObject* pObject;

    __forceinline explicit EntryRef(JsonObject& t) : pObject(&t) {}
};
struct OutRef
{
    Vector4_14090B8E0* p;

    __forceinline explicit OutRef(Vector4_14090B8E0* t) : p(t) {}
};
// Reads a "value" member with x, y, z and w into a vector; false (and zeros) when the object has none.
// 0x000000014090B8E0
bool sub_000000014090B8E0(JsonObject* pObject, void* pUnused, Vector4_14090B8E0* pOut)
{
    const EntryRef tObject(*pObject);
    alignas(8) char aFound[8];
    alignas(8) char aX[8];
    alignas(8) char aY[8];
    alignas(8) char aZ[8];
    alignas(8) char aW[8];
    Vector4_14090B8E0 tResult;
    bool bFound;
    const It tFound(*reinterpret_cast<It*>(FindMember(tObject.pObject, reinterpret_cast<JsonMember**>(aFound), "value")));
    if (tFound != MemberEnd(tObject.pObject))
    {
        struct Ref { JsonObject* p; } tRef;
        tRef.p = reinterpret_cast<JsonObject*>(&tFound.p->value);
        JsonObject*& tVector = tRef.p;
        Vector4_14090B8E0 t;
        ReadFloatTo(tVector, aX, "x", t.a[0]);
        ReadFloatTo(tVector, aY, "y", t.a[1]);
        ReadFloatTo(tVector, aZ, "z", t.a[2]);
        ReadFloatTo(tVector, aW, "w", t.a[3]);
        _mm_storeu_ps(tResult.a, _mm_loadu_ps(t.a));
        bFound = true;
    }
    else
    {
        tResult = Vector4_14090B8E0();
        bFound = false;
    }
    *pOut = tResult;
    return bFound;
}
