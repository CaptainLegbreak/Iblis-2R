int sub_0000000141002780(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, int n7, int nKind, void* p8);   // 0x0000000141002780

struct Shape_140FFF3F0
{
    char pad00[0x08];
    int nCount;                             // 0x08
};

// A zeroed four-float value.
struct Value_140FFF3F0
{
    float x, y, z, w;
};

// A view over items: data, count and flags.
struct View_140FFF3F0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nFlags;                             // 0x0C
};

// Runs 0x141002780 (kind 36) with two views over one zeroed scratch value, sized by the shape's count.
// 0x0000000140FFF3F0
int sub_0000000140FFF3F0(void* p1, Shape_140FFF3F0* pShape, void* p3, void* p4, int n7, void* p8)
{
    Value_140FFF3F0 tScratch;
    tScratch.x = 0.0f;
    tScratch.y = 0.0f;
    tScratch.z = 0.0f;
    tScratch.w = 0.0f;
    View_140FFF3F0 tFirst = { &tScratch, pShape->nCount, 0 };
    View_140FFF3F0 tSecond = { &tScratch, pShape->nCount, 0 };
    return sub_0000000141002780(p1, pShape, p3, p4, &tFirst, &tSecond, n7, 0x24, p8);
}
