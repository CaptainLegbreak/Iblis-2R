typedef int (*Fn3)(void*);

struct D2Unk140BB7220
{
    char pad00[0x8];
    Fn3 pfn08;
    void* p10;
};

// 0x0000000140BB7220
int sub_0000000140BB7220(D2Unk140BB7220* p1)
{
    Fn3 pValue1 = p1->pfn08;
    void* pValue2 = p1->p10;
    return pValue1(pValue2);
}
