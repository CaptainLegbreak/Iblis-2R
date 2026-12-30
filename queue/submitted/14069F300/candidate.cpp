// Finds the entity a key belongs to (searching on from the last hit), gives it a transform made from the description's position,
// rotation and scale, and tags it when the description asks for that.
#include <intrin.h>
struct Listener_1404E61C0
{
    void (*pfnNotify)(void* pContext, void* pSource, int nValue);
    void* pContext;
};
struct Notifier_1404E61C0
{
    char aUnk00[0x38];
    Listener_1404E61C0* pListenersBegin;   // 0x38
    Listener_1404E61C0* pListenersEnd;     // 0x40
};
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50
struct Pool_14053BB00;
struct Registry_14053BB00
{
    Pool_14053BB00& Assure();   // 0x000000014053BB00
};
struct Registry_14080BA10;
struct Pool_140175400;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
namespace
{
// The vector helpers are DirectXMath's: XMVectorGetX to GetW, XMVectorSetW and XMVectorScale.
inline float GetX_140B51B50(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline float GetW_140B51B50(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3))); }
inline __m128 SetW_140B51B50(__m128 v, float w) { __m128 r = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3)); __m128 t = _mm_set_ss(w); r = _mm_move_ss(r, t); return _mm_shuffle_ps(r, r, _MM_SHUFFLE(0, 2, 1, 3)); }
inline __m128 Scale_140B51B50(__m128 v, float f) { __m128 r = _mm_set_ps1(f); return _mm_mul_ps(r, v); }

union Vec4_140B51B50
{
    __m128 v;
    struct { float x, y, z, w; };

    Vec4_140B51B50() {}
    Vec4_140B51B50(__m128 t) : v(t) {}
    Vec4_140B51B50(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
};
struct Matrix_140B51B50
{
    __m128 r[4];
};

struct Scalar_140B51B50 { float f; };

// Makes the matrix of a position, a rotation and a scale.
// 0x0000000140B51B50
__declspec(noinline) Matrix_140B51B50 sub_0000000140B51B50(const __m128& vPosition, const __m128& qRotation, const __m128& vScale)
{
    const float x = GetX_140B51B50(qRotation);
    Scalar_140B51B50 tY;
    tY.f = GetY_140B51B50(qRotation);
    const float y = tY.f;   // non-original: through a struct, which gives the original's order of loads
    const float z = GetZ_140B51B50(qRotation);
    const float w = GetW_140B51B50(qRotation);
    Matrix_140B51B50 m;
    m.r[0] = Scale_140B51B50(Vec4_140B51B50(1.0f - (y + y) * y - (z + z) * z, (x + x) * y + (w + w) * z, (x + x) * z - (w + w) * y, 0.0f).v, GetX_140B51B50(vScale));
    m.r[1] = Scale_140B51B50(Vec4_140B51B50((x + x) * y - (w + w) * z, 1.0f - (x + x) * x - (z + z) * z, (y + y) * z + (w + w) * x, 0.0f).v, GetY_140B51B50(vScale));
    m.r[2] = Scale_140B51B50(Vec4_140B51B50((x + x) * z + (w + w) * y, (y + y) * z - (w + w) * x, 1.0f - (x + x) * x - (y + y) * y, 0.0f).v, GetZ_140B51B50(vScale));
    m.r[3] = SetW_140B51B50(vPosition, 1.0f);
    return m;
}
}

struct Attachment_14069B910
{
    Matrix_140B51B50 tLocal;                   // 0x00
    Matrix_140B51B50 tWorld;                   // 0x40
    Matrix_140B51B50 tPrevious;                // 0x80
    unsigned int nParent;                      // 0xC0

    // 0x1404BA490, inlined here.
    void SetLocal(const Matrix_140B51B50& t)
    {
        tLocal = t;
        if ((nParent & 0xFFFFF) == 0xFFFFF)
        {
            tPrevious = tWorld;
            tWorld = t;
        }
    }
};
Attachment_14069B910* sub_00000001404E5750(Pool_140175400* pPool, Registry_14080BA10* pRegistry, unsigned int nEntity);   // 0x00000001404E5750
// iblis: differs this unit's own types for the same values

struct Quat_14069F300
{
    float x, y, z, w;
    Quat_14069F300(const Quat_14069F300& t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};

struct Vec3_14069F300
{
    float x, y, z;

    Vec3_14069F300() {}
    Vec3_14069F300(float a, float b, float c) : x(a), y(b), z(c) {}
    Vec3_14069F300(const Vec3_14069F300& t) : x(t.x), y(t.y), z(t.z) {} 
};
union Vector_14069F300
{
    __m128 v;
    struct { float x, y, z, w; };

    Vector_14069F300(__m128 t) : v(t) {}
    operator __m128() const { return v; }
    Vector_14069F300(const Vec3_14069F300& t, float d) { x = t.x; y = t.y; z = t.z; w = d; }
    Vector_14069F300(const Quat_14069F300& t) { x = t.x; y = t.y; z = t.z; w = t.w; }
    Vector_14069F300(const Vector_14069F300& t) { v = t.v; }
};
struct Vec4_14069F300
{
    float x, y, z, w;

    Vec4_14069F300(const Vec3_14069F300& t, float d) { x = t.x; y = t.y; z = t.z; w = d; }
    operator __m128() const { return _mm_loadu_ps(&x); }
};
inline Matrix_140B51B50 Compose(const Vector_14069F300& vPosition, Vector_14069F300 qRotation, const Vec4_14069F300& vScale) { return sub_0000000140B51B50(*(const __m128*)&vPosition, *(const __m128*)&qRotation, *(const __m128*)&vScale); }

inline Matrix_140B51B50 MakeMatrix(const Vec3_14069F300& p, Vector_14069F300 q, const Vec3_14069F300& c) { return Compose(Vector_14069F300(p, 0.0f), Vector_14069F300(q).v, Vec4_14069F300(c, 1.0f)); }
// A thing's place in the world, and whether it gets the tag.
struct Source_14069F300
{
    Vec3_14069F300 vPosition;                  // 0x00
    Vec3_14069F300 vScale;                     // 0x0C
    Quat_14069F300 qRotation;                  // 0x18
    bool b28;                                  // 0x28

    Vec3_14069F300 GetPosition() const { return vPosition; }
    Vec3_14069F300 GetScale() const { return vScale; }
    Vector_14069F300 GetRotationVector() const { return Vector_14069F300(qRotation); }
    Matrix_140B51B50 GetMatrix() const { return MakeMatrix(GetPosition(), GetRotationVector(), GetScale()); }
};

struct Entry_14069F300
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_14069F300
{
    Entry_14069F300* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_14069F300* begin() const { return pData; }
    Entry_14069F300* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_14069F300
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_14069F300* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14069F300* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14069F300* Circular(Entry_14069F300* pBegin, Entry_14069F300* pEnd, Entry_14069F300* pHint, unsigned int nKey, const Table_14069F300* pTable)
{
    Entry_14069F300* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

struct Apply_14069F300
{
    Table_14069F300* pTable;                // 0x00

    void operator()(unsigned int nEntity, const Source_14069F300& tFrom, Attachment_14069B910& tTo) const
    {
        tTo.SetLocal(tFrom.GetMatrix());
        if (tFrom.b28)
        {
            void* const pRegistry = pTable->pRegistry;
            Notifier_1404E61C0* const pTags = (Notifier_1404E61C0*)&((Registry_14053BB00*)pRegistry)->Assure();
            sub_00000001404CAC50(pTags, nEntity);
            Listener_1404E61C0* const pEnd = pTags->pListenersEnd;
            for (Listener_1404E61C0* p = pTags->pListenersBegin; p != pEnd; ++p)
                p->pfnNotify(p->pContext, pRegistry, nEntity);
        }
    }
};
struct Visitor_14069F300
{
    Table_14069F300* pTable;                // 0x00
    Entry_14069F300** ppHint;               // 0x08
    const Apply_14069F300* pApply;          // 0x10

    void sub_000000014069F300(unsigned int nKey, const Source_14069F300& tFrom) const;   // 0x000000014069F300
};

// 0x000000014069F300
void Visitor_14069F300::sub_000000014069F300(unsigned int nKey, const Source_14069F300& tFrom) const
{
    Table_14069F300* const p = pTable;
    const Span_14069F300& t = reinterpret_cast<const Span_14069F300&>(p->pEntries);
    Entry_14069F300* const pHint = *ppHint;
    Entry_14069F300* const pFirst = t.begin();
    Entry_14069F300* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_140175400* const pPool = &((Registry_140175400*)pRegistry)->Assure();
        (*pApply)(nEntity, tFrom, *sub_00000001404E5750(pPool, (Registry_14080BA10*)pRegistry, nEntity));
    }
}
