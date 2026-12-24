// Unpacks a run-length coded block: a big-endian 32-bit unpacked size, then runs whose control byte gives the
// length (low seven bits + 32, capped at what is left) and copies that many bytes after it when the top bit is set,
// or writes zeros otherwise. Blocks shorter than five bytes fail.
#include <cstring>

// 0x0000000140AAD240
int sub_0000000140AAD240(unsigned char* pDst, unsigned int* pSize, const unsigned char* pSrc, unsigned int nSrcSize)
{
    const unsigned char* pEnd = pSrc + nSrcSize;
    if (nSrcSize < 5)
        return 0;
    const unsigned char* p = pSrc;
    unsigned int nLeft = *p++ << 24;
    nLeft |= *p++ << 16;
    nLeft |= *p++ << 8;
    nLeft |= *p++;
    *pSize = nLeft;
    while (p < pEnd)
    {
        unsigned char nControl = *p++;
        unsigned int nRun = (nControl & 0x7F) + 32;
        nRun = nRun < nLeft ? nRun : nLeft;
        unsigned long long nBytes = nRun;
        if (nControl & 0x80)
        {
            memcpy(pDst, p, nBytes);
            p += nBytes;
        }
        else
        {
            memset(pDst, 0, nBytes);
        }
        pDst += nBytes;
        nLeft -= nRun;
    }
    return 1;
}
