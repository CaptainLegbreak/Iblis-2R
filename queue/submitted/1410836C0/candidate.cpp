int sub_0000000141086A50(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, int n7, int nKind, void* p8);   // 0x0000000141086A50

struct Shape_1410836C0
{
    char pad00[0x08];
    int nCount;                             // 0x08
};

// A zeroed four-float value.
struct Value_1410836C0
{
    float x, y, z, w;
};

// A view over items: data, count and flags.
struct View_1410836C0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nFlags;                             // 0x0C
};

// Runs 0x141086A50 (kind 36) with two views over one zeroed scratch value, sized by the shape's count.
// 0x00000001410836C0
int sub_00000001410836C0(void* p1, Shape_1410836C0* pShape, void* p3, void* p4, int n7, void* p8)
{
    Value_1410836C0 tScratch;
    tScratch.x = 0.0f;
    tScratch.y = 0.0f;
    tScratch.z = 0.0f;
    tScratch.w = 0.0f;
    View_1410836C0 tFirst = { &tScratch, pShape->nCount, 0 };
    View_1410836C0 tSecond = { &tScratch, pShape->nCount, 0 };
    return sub_0000000141086A50(p1, pShape, p3, p4, &tFirst, &tSecond, n7, 0x24, p8);
}
