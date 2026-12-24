union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" int _mm_movemask_ps(__m128 a);

struct Box_1406F6C90
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
    char pad20[0x20];
};

struct BoxList_1406F6C90
{
    Box_1406F6C90* pData;                   // 0x00
    int nCount;                             // 0x08
    char pad0C[0x1C];
};

struct Boxes_1406F6C90
{
    char pad00[0x30];
    BoxList_1406F6C90 aLists[4];            // 0x30
};

struct EmptyBox_1406F6C90
{
    __m128 vMin;
    __m128 vMax;
};

extern const __m128 g_0000000141577F70;         // 0x0000000141577F70
extern EmptyBox_1406F6C90 g_0000000141CF23D0;   // 0x0000000141CF23D0

// The box for an id (list in the low two bits, index above them), or the shared empty box for a bad id.
static __forceinline const EmptyBox_1406F6C90* GetBox_1406F6C90(Boxes_1406F6C90* pBoxes, int nList, int nIndex)
{
    const BoxList_1406F6C90* pList = &pBoxes->aLists[nList];
    if (nIndex >= 0 && pList->nCount > nIndex)
        return reinterpret_cast<const EmptyBox_1406F6C90*>(&pList->pData[nIndex]);
    g_0000000141CF23D0.vMin = g_0000000141577F70;
    g_0000000141CF23D0.vMax = g_0000000141577F70;
    return &g_0000000141CF23D0;
}

// True when the two boxes overlap on x, y and z.
// 0x00000001406F6C90
bool sub_00000001406F6C90(Boxes_1406F6C90* pBoxes, int nFirst, int nSecond)
{
    const int nIndexB = nSecond >> 2;
    const int nListB = nSecond & 3;
    const int nIndexA = nFirst >> 2;
    const int nListA = nFirst & 3;
    const EmptyBox_1406F6C90* pA = GetBox_1406F6C90(pBoxes, nListA, nIndexA);
    const EmptyBox_1406F6C90* pB = GetBox_1406F6C90(pBoxes, nListB, nIndexB);
    const __m128 vGap = _mm_or_ps(_mm_sub_ps(pA->vMax, pB->vMin), _mm_sub_ps(pB->vMax, pA->vMin));
    return (_mm_movemask_ps(vGap) & 7) == 0;
}
