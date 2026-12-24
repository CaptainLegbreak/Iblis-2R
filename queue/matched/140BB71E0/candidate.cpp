struct D2Unk140BB71E0_1;
struct D2Unk140BB71E0_2;

typedef int (*Fn4)(void*, void*);

struct D2Unk140BB71E0_1
{
    char pad00[0x8];
    Fn4 pfn08;
    char pad10[0x8];
    void* p18;
};

struct D2Unk140BB71E0_2
{
    void* p00;
};

// 0x0000000140BB71E0
int sub_0000000140BB71E0(D2Unk140BB71E0_1* p1, D2Unk140BB71E0_2* p2)
{
    Fn4 pValue1 = p1->pfn08;
    void* pValue2 = p1->p18;
    void* pValue3 = p2->p00;
    return pValue1(pValue2, pValue3);
}
