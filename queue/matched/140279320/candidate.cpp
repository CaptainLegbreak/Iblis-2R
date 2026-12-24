// FNV-1a hash of a string, continued from nHash: each byte is xored in, then the hash is multiplied by the FNV prime.
// 0x0000000140279320
unsigned int sub_0000000140279320(const char* szText, unsigned int nHash)
{
    return *szText ? sub_0000000140279320(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}
