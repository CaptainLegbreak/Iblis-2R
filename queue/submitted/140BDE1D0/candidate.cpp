extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct DeflateState_140BDEB30
{
    char pad0000[0x10];
    unsigned char* pPendingBuf;   // +0x10
    char pad0018[0x10];
    unsigned int nPending;        // +0x28
    char pad002C[0x16E4];
    unsigned short nBitBuf;       // +0x1710
    char pad1712[0x2];
    int nBitValid;                // +0x1714
};

void sub_0000000140BDEB30(DeflateState_140BDEB30* s);   // 0x0000000140BDEB30

#define PUT_BYTE(s, c) { (s)->pPendingBuf[(s)->nPending++] = (unsigned char)(c); }
#define PUT_SHORT(s, w) { PUT_BYTE(s, (unsigned char)((w) & 0xff)); PUT_BYTE(s, (unsigned char)((unsigned short)(w) >> 8)); }
#define SEND_BITS(s, value, length) \
{ \
    int nLen = length; \
    if ((s)->nBitValid > 16 - nLen) \
    { \
        int nVal = (int)(value); \
        (s)->nBitBuf |= (unsigned short)nVal << (s)->nBitValid; \
        PUT_SHORT(s, (s)->nBitBuf); \
        (s)->nBitBuf = (unsigned short)nVal >> (16 - (s)->nBitValid); \
        (s)->nBitValid += nLen - 16; \
    } \
    else \
    { \
        (s)->nBitBuf |= (unsigned short)(value) << (s)->nBitValid; \
        (s)->nBitValid += nLen; \
    } \
}

// zlib _tr_stored_block: block header, align to a byte, the length and its complement, then the raw bytes.
// 0x0000000140BDE1D0
void sub_0000000140BDE1D0(DeflateState_140BDEB30* s, const char* pBuf, unsigned int nStoredLen, int bLast)
{
    SEND_BITS(s, (0 << 1) + bLast, 3);
    sub_0000000140BDEB30(s);
    PUT_SHORT(s, (unsigned short)nStoredLen);
    PUT_SHORT(s, (unsigned short)~nStoredLen);
    memcpy(s->pPendingBuf + s->nPending, pBuf, nStoredLen);
    s->nPending += nStoredLen;
}
