// Builds a four-character code from a string, most significant byte first.
inline unsigned int sub_00000001407A72E0_MakeFourCC(const char* szCode)
{
    unsigned int nCode = 0;
    for (; *szCode; ++szCode)
    {
        nCode = (nCode << 8) | (unsigned char)*szCode;
    }
    return nCode;
}

// 0x00000001407A72E0
unsigned int sub_00000001407A72E0()
{
    static unsigned int s_nCode = sub_00000001407A72E0_MakeFourCC("Wn64");
    return s_nCode;
}
