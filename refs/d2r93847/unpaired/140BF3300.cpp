struct sub_0000000140BF3300_Data
{
    char _unk0x00[0x8];
    float fValue8;                                        // +0x8
};

struct sub_0000000140BF3300_Holder
{
    void* pVTable;                                   // +0x00
    void* pObject;                                   // +0x08
};

sub_0000000140BF3300_Data* sub_0000000140A91130(void* pObject);   // 0x0000000140A91130

// 0x0000000140BF3300
float sub_0000000140BF3300(sub_0000000140BF3300_Holder* pHolder)
{
    if (!pHolder)
    {
        return 0.0f;
    }

    return sub_0000000140A91130(pHolder->pObject)->fValue8;
}
