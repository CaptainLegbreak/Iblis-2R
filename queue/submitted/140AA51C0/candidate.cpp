struct Table_140AA51C0 { unsigned int aa[5][0x100]; };
// The next number of the cipher's generator.
inline unsigned int Next(unsigned int& nSeed)
{
    nSeed = (nSeed * 125 + 3) % 0x2AAAAB;
    return nSeed;
}

// Fills the five tables of 256 numbers that names are hashed and blocks are ciphered with.
// 0x0000000140AA51C0
void sub_0000000140AA51C0(Table_140AA51C0* pTable)
{
    unsigned int nSeed = 0x100001;
    for (unsigned int i = 0; i < 0x100; ++i)
    {
        for (unsigned int j = 0; j < 5; ++j)
        {
            const unsigned int nHigh = Next(nSeed);
            pTable->aa[j][i] = (nHigh << 16) | (Next(nSeed) & 0xFFFF);
        }
    }
}
