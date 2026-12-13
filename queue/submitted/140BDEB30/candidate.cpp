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

#define PUT_BYTE(s, c) { (s)->pPendingBuf[(s)->nPending++] = (unsigned char)(c); }

// 0x0000000140BDEB30
void sub_0000000140BDEB30(DeflateState_140BDEB30* s)
{
    if (s->nBitValid > 8)
    {
        PUT_BYTE(s, s->nBitBuf & 0xFF);
        PUT_BYTE(s, s->nBitBuf >> 8);
    }
    else if (s->nBitValid > 0)
    {
        PUT_BYTE(s, s->nBitBuf);
    }
    s->nBitBuf = 0;
    s->nBitValid = 0;
}
