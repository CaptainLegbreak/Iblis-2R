typedef int (*Fn3)(void*);

struct D2Unk140C32190
{
    char pad00[0x8];
    Fn3 pfn08;
    void* p10;
};

// 0x0000000140C32190
int sub_0000000140C32190(D2Unk140C32190* p1)
{
    Fn3 pValue1 = p1->pfn08;
    void* pValue2 = p1->p10;
    return pValue1(pValue2);
}
