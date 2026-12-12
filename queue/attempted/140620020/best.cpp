struct __declspec(align(16)) Block_140620020
{
    float aValues[28];
};

struct Owner_140620020
{
    char pad0[0x60];
    char aBlock[0x70];   // 0x60
};

// 0x0000000140620020
void sub_0000000140620020(Owner_140620020* pOwner, const Block_140620020* pSource)
{
    *(__unaligned Block_140620020*)pOwner->aBlock = *pSource;
}
