struct D2Unk1400A7F90_1;
struct D2Unk1400A7F90_2;

typedef int (*Fn3)(int);

struct D2Unk1400A7F90_1
{
    char pad00[0x8];
    Fn3 pfn08;
};

struct D2Unk1400A7F90_2
{
    int n00;
};

// 0x00000001400A7F90
int sub_00000001400A7F90(D2Unk1400A7F90_1* p1, D2Unk1400A7F90_2* p2)
{
    Fn3 pValue1 = p1->pfn08;
    int nValue2 = p2->n00;
    return pValue1(nValue2);
}
