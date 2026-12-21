// 0x00000001414D06E0  builds a PKCS#1 v1.5 signature block in little-endian byte order: the 32-byte hash and the
// DigestInfo prefix reversed, then 00, FF padding, 01, 00; false when the output size does not fit.

#include <cstring>

// 0x00000001414D06E0
bool sub_00000001414D06E0(const unsigned char* pHash, void* pUnused, const unsigned char* pPrefix, unsigned long long nPrefix, unsigned char* pOut, unsigned long long nOut)
{
    if (nPrefix + 0x23 > nOut)
        return false;
    unsigned long long nPad = nOut - (nPrefix + 0x23);
    unsigned char* p = pOut;
    for (const unsigned char* q = pHash + 0x20; q != pHash; )
        *p++ = *--q;
    for (unsigned long long i = nPrefix; i; --i)
        *p++ = pPrefix[i - 1];
    *p++ = 0;
    memset(p, 0xFF, nPad);
    p += nPad;
    *p++ = 1;
    *p = 0;
    return (unsigned long long)(p - pOut + 1) == nOut;
}
