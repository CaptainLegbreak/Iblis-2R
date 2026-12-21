struct D2Unk140D65020_1;
struct D2Unk140D65020_2;

typedef int (*Fn3)(void*, void*, void*);

struct D2Unk140D65020_1
{
    void* p00;
};

struct D2Unk140D65020_2
{
    char pad00[0x8];
    Fn3 pfn08;
};

// 0x0000000140D65020
int sub_0000000140D65020(D2Unk140D65020_2* p1, D2Unk140D65020_1* p2, void* p3, void* p4)
{
    void* pValue1 = p2->p00;
    Fn3 pValue2 = p1->pfn08;
    return pValue2(pValue1, p3, p4);
}
