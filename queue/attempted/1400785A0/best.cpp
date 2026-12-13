unsigned long long sub_0000000140078500(unsigned long long nHash, const unsigned char* pByte);   // 0x0000000140078500

inline unsigned long long HashBool(unsigned long long nHash, const bool& bValue)
{
    return sub_0000000140078500(nHash, (const unsigned char*)&bValue);
}

// 0x00000001400785A0
unsigned long long sub_00000001400785A0(unsigned long long nHash, int nValue)
{
    bool& bFirst = *(bool*)&nValue;
    bFirst = true;
    return HashBool(HashBool(HashBool(HashBool(nHash, bFirst), false), false), false);
}
