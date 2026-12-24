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

extern const __m128 g_0000000141578640;    // 0x0000000141578640
// zero vector
extern const float g_0000000141735578;     // 0x0000000141735578
// smallest squared length that is normalised
extern const __m128 g_0000000141738260;    // 0x0000000141738260
// 0.5 in every lane

struct Vector_1407280C0
{
    __m128 m;

    __forceinline Vector_1407280C0& operator+=(const Vector_1407280C0& o)
    {
        m = _mm_add_ps(o.m, m);
        return *this;
    }
};

struct Vertex_1407280C0
{
    unsigned char pad00[0x30];
    __m128 vPosition;                       // 0x30
};

struct Edge_1407280C0
{
    unsigned char pad00[8];
    Vertex_1407280C0* pVertex;              // 0x08
    unsigned char pad10[0x10];
    Edge_1407280C0* pNext;                  // 0x20
};

struct Face_1407280C0
{
    unsigned char pad00[8];
    Edge_1407280C0* pFirstEdge;             // 0x08
    unsigned char pad10[0x20];
    Vector_1407280C0 vNormal;               // 0x30
    Vector_1407280C0 vCenter;               // 0x40
    __m128 vArea;                           // 0x50
    int nCorners;                           // 0x60

    void Update();
};

static __forceinline __m128 Cross_1407280C0(__m128 a, __m128 b)
{
    const __m128 r = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, 0xC9), a), _mm_mul_ps(_mm_shuffle_ps(a, a, 0xC9), b));
    return _mm_shuffle_ps(r, r, 0xC9);
}

// 0x00000001407280C0
void Face_1407280C0::Update()
{
    Edge_1407280C0* pEdge = pFirstEdge;
    const __m128 vZero = g_0000000141578640;
    vCenter.m = vZero;
    vNormal.m = vZero;
    nCorners = 0;
    const __m128 vOrigin = pEdge->pVertex->vPosition;
    Edge_1407280C0* pNext;
    do
    {
        pNext = pEdge->pNext;
        const __m128 a = _mm_sub_ps(pEdge->pVertex->vPosition, vOrigin);
        const __m128 b = _mm_sub_ps(pNext->pVertex->vPosition, vOrigin);
        pEdge = pNext;
        const Vector_1407280C0 vCross = { Cross_1407280C0(a, b) };
        vNormal += vCross;
        const Vector_1407280C0 vOffset = { a };
        vCenter += vOffset;
        ++nCorners;
    } while (pNext != pFirstEdge);

    const __m128 vSquares = _mm_mul_ps(vNormal.m, vNormal.m);
    const __m128 vYZ = _mm_shuffle_ps(vSquares, vSquares, 0x99);
    const __m128 vLengthSq = _mm_add_ss(_mm_add_ss(vSquares, vYZ), _mm_shuffle_ps(vYZ, vYZ, 0x55));
    const __m128 vLength = _mm_sqrt_ss(vLengthSq);
    vArea = _mm_mul_ps(_mm_shuffle_ps(vLength, vLength, 0), g_0000000141738260);
    if (_mm_comigt_ss(vLengthSq, _mm_load_ss(&g_0000000141735578)))
    {
        const __m128 vInverse = _mm_div_ss(_mm_set_ss(1.0f), vLength);
        vNormal.m = _mm_mul_ps(_mm_shuffle_ps(vInverse, vInverse, 0), vNormal.m);
    }
    else
        vNormal.m = vZero;
    vCenter.m = _mm_add_ps(_mm_mul_ps(_mm_set_ps1(1.0f / (float)nCorners), vCenter.m), vOrigin);
}
