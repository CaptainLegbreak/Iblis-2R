// Accessor shape read from the disassembly.

// Hashes this source file's path (__FILE__ including its terminator), skipping the path separators.
// The binary is an LTCG specialization of the path hash with __FILE__ propagated in; the byte being hashed lives in
// the dead first argument's home slot, which the 8-byte parameter reproduces.
unsigned long long sub_0000000140078500(unsigned long long nHash, const unsigned char* pByte);   // 0x0000000140078500

// 0x00000001401927A0
unsigned long long sub_00000001401927A0(unsigned long long nByte)
{
    unsigned long long nHash = 0x7C68A63F07621115ull;
#define PATH_1401927A0 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\trade.cpp"
    const char* aPath = PATH_1401927A0;
    for (unsigned long long i = 0; i < sizeof(PATH_1401927A0); ++i)
    {
        if (aPath[i] != '/' && aPath[i] != '\\')
        {
            unsigned char* pByte = reinterpret_cast<unsigned char*>(&nByte);
            *pByte = aPath[i];
            sub_0000000140078500(nHash, pByte);
        }
    }
    return nHash;
}
