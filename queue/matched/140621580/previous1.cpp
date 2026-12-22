#include <emmintrin.h>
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

struct JsonIterator
{
    JsonMember* ptr;
    JsonIterator() {}
    explicit JsonIterator(JsonMember* p) : ptr(p) {}
    JsonIterator(const JsonIterator& it) : ptr(it.ptr) {}
    JsonIterator& operator=(const JsonIterator& it) { ptr = it.ptr; return *this; }
    bool operator==(const JsonIterator& that) const { return ptr == that.ptr; }
    bool operator!=(const JsonIterator& that) const { return ptr != that.ptr; }
    JsonMember* operator->() const { return ptr; }
};
JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
struct JsonRef_140621580
{
    JsonObject* pObject;
    JsonRef_140621580(const JsonRef_140621580& other) : pObject(other.pObject) {}
    JsonIterator End() const { return JsonIterator(&reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull)[pObject->nSize]); }
};
// Reads a number member into a float, 0 when the member is missing.
inline void ReadFloat_140621580(const JsonRef_140621580& tJson, const void* pName, float* pOut)
{
    JsonIterator tOut;
    JsonIterator it(*reinterpret_cast<JsonIterator*>(sub_0000000140069470(tJson.pObject, &tOut.ptr, pName)));
    if (it != tJson.End())
        *pOut = (float)it->value.GetDouble();
    else
        *pOut = 0.0f;
}
struct Vector3_140621580
{
    float a[3];
};

// XMLoadFloat3's SSE form: x and y as one 8-byte load, z alone, the fourth lane 0.
inline __m128 Load_140621580(const Vector3_140621580* pSource)
{
    __m128 vXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(pSource->a)));
    __m128 vZ = _mm_load_ss(&pSource->a[2]);
    return _mm_movelh_ps(vXY, vZ);
}

bool sub_00000001407C8DD0(JsonRef_140621580 tJson, const char* szName, Vector3_140621580* pOut, bool bRequired);   // 0x00000001407C8DD0

struct Capsule_140621580
{
    char unk0x00[0x4F];
    bool b4F;                               // 0x4F
    char unk0x50[0x5A - 0x50];
    unsigned short n5A;                     // 0x5A
    char unk0x5C[0x60 - 0x5C];
    float vBottom[4];                       // 0x60
    float vTop[4];                          // 0x70
    float fRadius;                          // 0x80
};

// The two ends as vectors, both loaded before either is stored.
struct Ends_140621580
{
    __m128 vBottom;
    __m128 vTop;
    __forceinline Ends_140621580(__m128 a, __m128 b) : vBottom(a), vTop(b) {}
};

// Loads the capsule's "bottom", "top" and "radius" from JSON (radius 0 when absent) and marks it changed.
// 0x0000000140621580
void sub_0000000140621580(Capsule_140621580* pThis, const JsonRef_140621580& tJson)
{
    Vector3_140621580 vBottom;
    Vector3_140621580 vTop;
    sub_00000001407C8DD0(tJson, "bottom", &vBottom, false);
    sub_00000001407C8DD0(tJson, "top", &vTop, false);
    ReadFloat_140621580(tJson, "radius", &pThis->fRadius);
    const Ends_140621580 tEnds(Load_140621580(&vBottom), Load_140621580(&vTop));
    _mm_storeu_ps(pThis->vTop, tEnds.vTop);
    _mm_storeu_ps(pThis->vBottom, tEnds.vBottom);
    pThis->b4F = true;
    pThis->n5A = 2;
}
