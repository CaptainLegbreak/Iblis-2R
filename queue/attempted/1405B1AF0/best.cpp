// iblis: std:c++17
#include <emmintrin.h>
#include <string.h>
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
JsonMember** sub_0000000140066420(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140066420
struct JsonRef_1405B1AF0
{
    JsonObject* pObject;
    JsonRef_1405B1AF0(const JsonRef_1405B1AF0& other) : pObject(other.pObject) {}
    JsonIterator End() const { return JsonIterator(&reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull)[pObject->nSize]); }
};
// Reads a number member into a float, 0 when the member is missing.
inline void ReadFloat_1405B1AF0(const JsonRef_1405B1AF0& tJson, const void* pName, float* pOut)
{
    JsonIterator tOut;
    JsonIterator it(*reinterpret_cast<JsonIterator*>(sub_0000000140066420(tJson.pObject, &tOut.ptr, pName)));
    if (it != tJson.End())
        *pOut = (float)it->value.GetDouble();
    else
        *pOut = 0.0f;
}
struct Vector3_1405B1AF0
{
    float a[3];
};

// XMLoadFloat3's SSE form: x and y as one 8-byte load, z alone, the fourth lane 0.
inline __m128 Load_1405B1AF0(const Vector3_1405B1AF0* pSource)
{
    __m128 vXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(pSource->a)));
    __m128 vZ = _mm_load_ss(&pSource->a[2]);
    return _mm_movelh_ps(vXY, vZ);
}

bool sub_0000000140758090(JsonRef_1405B1AF0 tJson, const char* szName, Vector3_1405B1AF0* pOut, bool bRequired);   // 0x0000000140758090

struct Shape_1405B1AF0
{
    float x0[4], x1[4], x2[4], x3[4];
};
void sub_00000001406FF260(Shape_1405B1AF0* pShape, const __m128* pBottom, const __m128* pTop, float fRadius);   // 0x00000001406FF260

struct Capsule_1405B1AF0
{
    char unk0x00[0x4F];
    unsigned char n4F;                      // 0x4F
    char unk0x50[0x5A - 0x50];
    unsigned short n5A;                     // 0x5A
    char unk0x5C[0x60 - 0x5C];
    float vBottom[4];                       // 0x60
    float vTop[4];                          // 0x70
    float fRadius;                          // 0x80
    char unk0x84[0x04];
    Shape_1405B1AF0 tShape;                 // 0x88
};

// The two ends as vectors, both loaded before either is stored.
struct Ends_1405B1AF0
{
    __m128 vBottom;
    __m128 vTop;
    __forceinline Ends_1405B1AF0() {}
    __forceinline Ends_1405B1AF0(__m128 a, __m128 b) : vBottom(a), vTop(b) {}
};

// A point read as three floats and used as a vector of four.
union Point_1405B1AF0
{
    Vector3_1405B1AF0 v;
    __m128 q;
    __forceinline Point_1405B1AF0() {}
};

// Loads the capsule's "bottom", "top" and "radius" from JSON (radius 0 when absent) and builds its shape afresh.
// 0x00000001405B1AF0
void sub_00000001405B1AF0(Capsule_1405B1AF0* pThis, const JsonRef_1405B1AF0& tJson)
{
    Point_1405B1AF0 a[2];
    Point_1405B1AF0& tBottom = a[0];
    Point_1405B1AF0& tTop = a[1];
    sub_0000000140758090(tJson, "bottom", &tBottom.v, false);
    sub_0000000140758090(tJson, "top", &tTop.v, false);
    ReadFloat_1405B1AF0(tJson, "radius", &pThis->fRadius);
    const __m128 v0 = Load_1405B1AF0(&tBottom.v);
    const __m128 v1 = Load_1405B1AF0(&tTop.v);
    pThis->tShape = Shape_1405B1AF0();
    pThis->n4F = 2;
    pThis->n5A = 4;
    _mm_storeu_ps(pThis->vBottom, v0);
    tBottom.q = v0;
    _mm_storeu_ps(pThis->vTop, v1);
    tTop.q = v1;
    sub_00000001406FF260(&pThis->tShape, &tBottom.q, &tTop.q, pThis->fRadius);
}
