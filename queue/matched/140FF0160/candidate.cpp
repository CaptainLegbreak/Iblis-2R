struct List_140F95C90
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Batch_140FF0160
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    int nType;                              // 0x0C
};
struct Vector3_140FF0160
{
    float x, y, z;
};
extern Vector3_140FF0160 g_0000000141C490E0;   // 0x0000000141C490E0

struct Object_140FF0160
{
    char pad00[0x88];
    void* p88;                              // 0x88
};

void sub_0000000140FF68C0(void* pOut, const List_140F95C90* pList, void* pSecond, unsigned int nSecondStride, void* pThird, unsigned int nThirdStride, int nFlags, int nOffset);   // 0x0000000140FF68C0

// Passes a batch of triangles on with one constant vector and its negation for all of them.
// 0x0000000140FF0160
bool sub_0000000140FF0160(Object_140FF0160* pThis, const Batch_140FF0160* pBatch)
{
    if (pBatch->nType != 0xC)
        return false;
    Vector3_140FF0160 vThird = g_0000000141C490E0;
    Vector3_140FF0160 vSecond = {-g_0000000141C490E0.x, -g_0000000141C490E0.y, -g_0000000141C490E0.z};
    List_140F95C90 tScaled;
    tScaled.pData = pBatch->pData;
    tScaled.nCount = pBatch->nCount * 3;
    sub_0000000140FF68C0(pThis->p88, &tScaled, &vSecond, 0, &vThird, 0, 0, 0);
    return true;
}
