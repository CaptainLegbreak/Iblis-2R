#include <cstring>
#include <stdlib.h>

struct FrameHeader_1412CB640
{
    bool bFin;                          // 0x00
    bool bRsv1;                         // 0x01
    bool bRsv2;                         // 0x02
    bool bRsv3;                         // 0x03
    unsigned char nOpcode;              // 0x04
    bool bMasked;                       // 0x05
    unsigned int nMaskKey;              // 0x08
    unsigned long long nPayloadLength;  // 0x10
};

// Writes a WebSocket frame (header, optional mask key, payload) into the buffer, masking the payload when asked.
// Returns false when the buffer is too small.
// 0x00000001412CB640
bool sub_00000001412CB640(const FrameHeader_1412CB640* pHeader, const void* pPayload, unsigned long long nPayloadSize, unsigned char* pOut, unsigned long long nOutSize)
{
    unsigned long long nBits = 16;
    if (pHeader->nPayloadLength >= 0x7E)
        nBits = pHeader->nPayloadLength < 0xFFFF ? 32 : 80;
    if (nOutSize < (pHeader->bMasked ? nBits + 32 : nBits) / 8 + pHeader->nPayloadLength)
        return false;

    pOut[0] = (pHeader->bRsv1 ? 0x40 : 0) | (pHeader->bRsv2 ? 0x20 : 0) | (pHeader->bRsv3 ? 0x10 : 0) | (pHeader->bFin ? 0x80 : 0) | (pHeader->nOpcode & 0xF);
    unsigned char nMaskBit = pHeader->bMasked ? 0x80 : 0;
    pOut[1] = nMaskBit;
    unsigned long long nOffset;
    if (pHeader->nPayloadLength < 0x7E)
    {
        pOut[1] = nMaskBit | (pHeader->nPayloadLength & 0x7F);
        nOffset = 2;
    }
    else if (pHeader->nPayloadLength < 0xFFFF)
    {
        pOut[1] = nMaskBit | 0x7E;
        nOffset = 4;
        *(unsigned short*)(pOut + 2) = _byteswap_ushort((unsigned short)pHeader->nPayloadLength);
    }
    else
    {
        pOut[1] = nMaskBit | 0x7F;
        nOffset = 10;
        *(unsigned long long*)(pOut + 2) = _byteswap_uint64(pHeader->nPayloadLength);
    }
    if (pHeader->bMasked)
    {
        *(unsigned int*)(pOut + nOffset) = _byteswap_ulong(pHeader->nMaskKey);
        nOffset += 4;
    }
    if (nPayloadSize)
    {
        unsigned char* pData = pOut + nOffset;
        memcpy(pData, pPayload, nPayloadSize);
        if (pHeader->bMasked)
        {
            unsigned int nKey = pHeader->nMaskKey;
            if (nKey)
            {
                unsigned char aKey[4];
                aKey[0] = (unsigned char)(nKey >> 24);
                aKey[1] = (unsigned char)(nKey >> 16);
                aKey[2] = (unsigned char)(nKey >> 8);
                aKey[3] = (unsigned char)nKey;
                unsigned char* pEnd = pOut + nOffset + nPayloadSize;
                if (pData != pEnd)
                {
                    unsigned long long i = 0;
                    do
                    {
                        *pData ^= aKey[i & 3];
                        ++i;
                    } while (++pData != pEnd);
                }
            }
        }
    }
    return true;
}
