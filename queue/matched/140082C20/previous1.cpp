struct D2UnkGlobal141E11688
{
    char pad00[0x5C];
    unsigned char n5C;              // 0x5C
};

extern D2UnkGlobal141E11688* g_0000000141E11688;   // 0x0000000141E11688

// 0x0000000140082C20
bool sub_0000000140082C20()
{
    if (g_0000000141E11688 != nullptr)
    {
        return g_0000000141E11688->n5C == 1;
    }
    return false;
}
