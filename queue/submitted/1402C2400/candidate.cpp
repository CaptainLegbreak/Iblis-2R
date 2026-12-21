// FNV-1a hash of a string, continued from nHash: each byte is xored in, then the hash is multiplied by the FNV prime.
// 0x00000001402C2400
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001402C2400(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}
