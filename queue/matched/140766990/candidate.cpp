union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" int _mm_movemask_ps(__m128 a);

struct Box_140766990
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
    char pad20[0x20];
};

struct BoxList_140766990
{
    Box_140766990* pData;                   // 0x00
    int nCount;                             // 0x08
    char pad0C[0x1C];
};

struct Boxes_140766990
{
    char pad00[0x30];
    BoxList_140766990 aLists[4];            // 0x30
};

struct EmptyBox_140766990
{
    __m128 vMin;
    __m128 vMax;
};

extern const __m128 g_0000000141659D60;         // 0x0000000141659D60
extern EmptyBox_140766990 g_0000000141DE15E0;   // 0x0000000141DE15E0

// The box for an id (list in the low two bits, index above them), or the shared empty box for a bad id.
static __forceinline const EmptyBox_140766990* GetBox_140766990(Boxes_140766990* pBoxes, int nList, int nIndex)
{
    const BoxList_140766990* pList = &pBoxes->aLists[nList];
    if (nIndex >= 0 && pList->nCount > nIndex)
        return reinterpret_cast<const EmptyBox_140766990*>(&pList->pData[nIndex]);
    g_0000000141DE15E0.vMin = g_0000000141659D60;
    g_0000000141DE15E0.vMax = g_0000000141659D60;
    return &g_0000000141DE15E0;
}

// True when the two boxes overlap on x, y and z.
// 0x0000000140766990
bool sub_0000000140766990(Boxes_140766990* pBoxes, int nFirst, int nSecond)
{
    const int nIndexB = nSecond >> 2;
    const int nListB = nSecond & 3;
    const int nIndexA = nFirst >> 2;
    const int nListA = nFirst & 3;
    const EmptyBox_140766990* pA = GetBox_140766990(pBoxes, nListA, nIndexA);
    const EmptyBox_140766990* pB = GetBox_140766990(pBoxes, nListB, nIndexB);
    const __m128 vGap = _mm_or_ps(_mm_sub_ps(pA->vMax, pB->vMin), _mm_sub_ps(pB->vMax, pA->vMin));
    return (_mm_movemask_ps(vGap) & 7) == 0;
}
