struct sub_0000000140BF32D0_Data
{
    char _unk0x00[0xC];
    float fValueC;                                        // +0xC
};

struct sub_0000000140BF32D0_Holder
{
    void* pVTable;                                   // +0x00
    void* pObject;                                   // +0x08
};

sub_0000000140BF32D0_Data* sub_0000000140A91130(void* pObject);   // 0x0000000140A91130

// 0x0000000140BF32D0
float sub_0000000140BF32D0(sub_0000000140BF32D0_Holder* pHolder)
{
    if (!pHolder)
    {
        return 0.0f;
    }

    return sub_0000000140A91130(pHolder->pObject)->fValueC;
}
