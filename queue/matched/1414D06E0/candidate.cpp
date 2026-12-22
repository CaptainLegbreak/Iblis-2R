// 0x00000001414D06E0  builds a PKCS#1 v1.5 signature block in little-endian byte order: the 32-byte hash and the
// DigestInfo prefix reversed, then 00, FF padding, 01, 00; false when the output size does not fit.

#include <cstring>

// 0x00000001414D06E0
bool sub_00000001414D06E0(const unsigned char* pHash, void* pUnused, const unsigned char* pPrefix, unsigned long long nPrefix, unsigned char* pOut, unsigned long long nOut)
{
    unsigned char* p = pOut;
    const unsigned long long nUsed = nPrefix + 0x23;
    if (nUsed > nOut)
        return false;
    const unsigned long long nPad = nOut - nUsed;
    for (unsigned long long i = 0; i < 0x20; i += 2, p += 2)
    {
        p[0] = pHash[0x1F - i];
        p[1] = pHash[0x1E - i];
    }
    for (unsigned long long i = 0; i < nPrefix; ++i)
        *p++ = pPrefix[nPrefix - 1 - i];
    *p++ = 0;
    memset(p, 0xFF, nPad);
    p += nPad;
    *p++ = 1;
    *p++ = 0;
    if ((unsigned long long)(p - pOut) != nOut)
        return false;
    return true;
}
