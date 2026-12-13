// 0x0000000140B0D220
unsigned int sub_0000000140B0D220(unsigned int nValue)
{
    if (nValue & 0x8000)
        return nValue & 0x7FFF;
    return 0;
}
