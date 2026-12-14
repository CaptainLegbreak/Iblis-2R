// Builds a four-character code from a string, most significant byte first.
inline unsigned int sub_0000000140818400_MakeFourCC(const char* szCode)
{
    unsigned int nCode = 0;
    for (; *szCode; ++szCode)
    {
        nCode = (nCode << 8) | (unsigned char)*szCode;
    }
    return nCode;
}

// 0x0000000140818400
unsigned int sub_0000000140818400()
{
    static unsigned int s_nCode = sub_0000000140818400_MakeFourCC("Wn64");
    return s_nCode;
}
