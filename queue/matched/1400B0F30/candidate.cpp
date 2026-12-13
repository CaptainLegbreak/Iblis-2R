unsigned long long sub_0000000140078500(unsigned long long nHash, const unsigned char* pByte);   // 0x0000000140078500

// 0x00000001400B0F30
unsigned long long sub_00000001400B0F30(const unsigned char* pPath)
{
    unsigned long long nHash = 0x7C68A63F07621115ull;
    for (unsigned long long i = 0; i < 0x49; ++i)
    {
        if (pPath[i] != '/' && pPath[i] != '\\')
        {
            unsigned char c = pPath[i];
            sub_0000000140078500(nHash, &c);
        }
    }
    return nHash;
}
