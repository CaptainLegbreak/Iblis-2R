unsigned long long sub_0000000140078500(unsigned long long nHash, const unsigned char* pByte);   // 0x0000000140078500

// Mixes four flags into a hash, one byte each.
__forceinline unsigned long long HashBools(unsigned long long nHash, const bool& b0, const bool& b1, const bool& b2, const bool& b3)
{
    return sub_0000000140078500(
        sub_0000000140078500(
            sub_0000000140078500(sub_0000000140078500(nHash, (const unsigned char*)&b0), (const unsigned char*)&b1),
            (const unsigned char*)&b2),
        (const unsigned char*)&b3);
}

// 0x00000001400785A0
unsigned long long sub_00000001400785A0(unsigned long long nHash, int nKind)
{
    nKind = 1;                                      // every caller passes 1: LTCG made it a constant
    return HashBools(nHash, nKind == 1, nKind == 2, nKind == 3, nKind == 4);
}
