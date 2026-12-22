struct List_141019F60
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Batch_141074430
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    int nType;                              // 0x0C
};
struct Vector3_141074430
{
    float x, y, z;
};
extern Vector3_141074430 g_0000000141D382C0;   // 0x0000000141D382C0

struct Object_141074430
{
    char pad00[0x88];
    void* p88;                              // 0x88
};

void sub_000000014107AB90(void* pOut, const List_141019F60* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x000000014107AB90

// Passes a batch of triangles on with one constant vector and its negation for all of them.
// 0x0000000141074430
bool sub_0000000141074430(Object_141074430* pThis, const Batch_141074430* pBatch)
{
    if (pBatch->nType != 0xC)
        return false;
    Vector3_141074430 vThird = g_0000000141D382C0;
    Vector3_141074430 vSecond = {-g_0000000141D382C0.x, -g_0000000141D382C0.y, -g_0000000141D382C0.z};
    List_141019F60 tScaled;
    tScaled.pData = pBatch->pData;
    tScaled.nCount = pBatch->nCount * 3;
    sub_000000014107AB90(pThis->p88, &tScaled, &vSecond, 0, &vThird, 0, 0, 0);
    return true;
}
