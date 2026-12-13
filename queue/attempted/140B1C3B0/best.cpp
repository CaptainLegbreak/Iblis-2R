extern const unsigned char g_00000001416A5EF0[];   // 0x00000001416A5EF0

const unsigned int* sub_0000000140B1EF60();   // 0x0000000140B1EF60

// Storm's HashString (SFILE.CPP) for hash type 3, the file key: the crypt table comes from 0x140B1EF60, which
// builds it on first use, and the upper-case table replaces toupper.
// 0x0000000140B1C3B0
unsigned int sub_0000000140B1C3B0(const char* szString)
{
    unsigned int nSeed1 = 0x7FED7FED;
    if (szString)
    {
        const unsigned int* pCryptTable = sub_0000000140B1EF60();
        unsigned int nSeed2 = 0xEEEEEEEE;
        while (*szString)
        {
            unsigned int nChar = g_00000001416A5EF0[(unsigned char)*szString++];
            nSeed1 = (pCryptTable + (3 << 8))[nChar] ^ (nSeed1 + nSeed2);
            nSeed2 = nChar + nSeed2 + (nSeed2 << 5) + nSeed1 + 3;
        }
    }
    return nSeed1;
}
