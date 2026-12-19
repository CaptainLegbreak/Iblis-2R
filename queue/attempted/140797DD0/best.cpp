// Recomputes a polygon face's normal, area and centre from its circular edge list: the cross products of the
// corner offsets from the first corner are summed into the normal (its length halved is the area), and the offsets
// are averaged into the centre. A normal too short to normalise is left as zero.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sqrt_ss(__m128 a);
extern "C" __m128 _mm_set_ps1(float f);
extern "C" __m128 _mm_set_ss(float f);
extern "C" int _mm_comigt_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_div_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);

extern const __m128 g_000000014165A3E0;    // 0x000000014165A3E0
// zero vector
extern const float g_0000000141822238;     // 0x0000000141822238
// smallest squared length that is normalised
extern const __m128 g_0000000141824F20;    // 0x0000000141824F20
// 0.5 in every lane

struct Vector_140797DD0
{
    __m128 m;

    __forceinline Vector_140797DD0& operator+=(const Vector_140797DD0& o)
    {
        m = _mm_add_ps(o.m, m);
        return *this;
    }
};

struct Vertex_140797DD0
{
    unsigned char pad00[0x30];
    __m128 vPosition;                       // 0x30
};

struct Edge_140797DD0
{
    unsigned char pad00[8];
    Vertex_140797DD0* pVertex;              // 0x08
    unsigned char pad10[0x10];
    Edge_140797DD0* pNext;                  // 0x20
};

struct Face_140797DD0
{
    unsigned char pad00[8];
    Edge_140797DD0* pFirstEdge;             // 0x08
    unsigned char pad10[0x20];
    Vector_140797DD0 vNormal;               // 0x30
    Vector_140797DD0 vCenter;               // 0x40
    __m128 vArea;                           // 0x50
    int nCorners;                           // 0x60

    void Update();
};

static __forceinline __m128 Cross_140797DD0(__m128 a, __m128 b)
{
    const __m128 r = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, 0xC9), a), _mm_mul_ps(_mm_shuffle_ps(a, a, 0xC9), b));
    return _mm_shuffle_ps(r, r, 0xC9);
}

// 0x0000000140797DD0
void Face_140797DD0::Update()
{
    Edge_140797DD0* pEdge = pFirstEdge;
    const __m128 vZero = g_000000014165A3E0;
    vCenter.m = vZero;
    vNormal.m = vZero;
    nCorners = 0;
    const __m128 vOrigin = pEdge->pVertex->vPosition;
    Edge_140797DD0* pNext;
    do
    {
        pNext = pEdge->pNext;
        const __m128 a = _mm_sub_ps(pEdge->pVertex->vPosition, vOrigin);
        const __m128 b = _mm_sub_ps(pNext->pVertex->vPosition, vOrigin);
        pEdge = pNext;
        const Vector_140797DD0 vCross = { Cross_140797DD0(a, b) };
        vNormal += vCross;
        const Vector_140797DD0 vOffset = { a };
        vCenter += vOffset;
        ++nCorners;
    } while (pNext != pFirstEdge);

    const __m128 vSquares = _mm_mul_ps(vNormal.m, vNormal.m);
    const __m128 vYZ = _mm_shuffle_ps(vSquares, vSquares, 0x99);
    const __m128 vLengthSq = _mm_add_ss(_mm_add_ss(vSquares, vYZ), _mm_shuffle_ps(vYZ, vYZ, 0x55));
    const __m128 vLength = _mm_sqrt_ss(vLengthSq);
    vArea = _mm_mul_ps(_mm_shuffle_ps(vLength, vLength, 0), g_0000000141824F20);
    if (_mm_comigt_ss(vLengthSq, _mm_load_ss(&g_0000000141822238)))
    {
        const __m128 vInverse = _mm_div_ss(_mm_set_ss(1.0f), vLength);
        vNormal.m = _mm_mul_ps(_mm_shuffle_ps(vInverse, vInverse, 0), vNormal.m);
    }
    else
        vNormal.m = vZero;
    vCenter.m = _mm_add_ps(_mm_mul_ps(_mm_set_ps1(1.0f / (float)nCorners), vCenter.m), vOrigin);
}
