void* sub_000000014108A9F0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x000000014108A9F0

struct Shape_1410873C0
{
    char pad00[0x08];
    int nCount;                             // 0x08
};

// A zeroed three-word value.
struct Value_1410873C0
{
    int a[3];
};

// A view over items: data, count and flags.
struct View_1410873C0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nFlags;                             // 0x0C
};

// Runs 0x14108A9F0 with two views over one zeroed scratch value, sized by the shape's count.
// 0x00000001410873C0
void* sub_00000001410873C0(void* pA, Shape_1410873C0* pShape, void* pC, void* pD, int nG, void* pI)
{
    Value_1410873C0 tScratch;
    tScratch.a[0] = 0;
    tScratch.a[1] = 0;
    tScratch.a[2] = 0;
    View_1410873C0 tFirst = { &tScratch, pShape->nCount, 0 };
    View_1410873C0 tSecond = { &tScratch, pShape->nCount, 0 };
    return sub_000000014108A9F0(pA, pShape, pC, pD, &tFirst, &tSecond, nG, true, pI);
}
