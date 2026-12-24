// 0x0000000140A93490
unsigned int sub_0000000140A93490(unsigned int nValue)
{
    if (nValue & 0x8000)
        return nValue & 0x7FFF;
    return 0;
}
