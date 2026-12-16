// zlib slide_hash: slides the hash heads and the previous-match chain down by one window.
struct DeflateState_140BD9BA0
{
    char aUnk00[0x44];
    unsigned int nWindowSize;               // 0x44 w_size
    char aUnk48[0x60 - 0x48];
    unsigned short* pPrev;                  // 0x60 prev
    unsigned short* pHead;                  // 0x68 head
    unsigned int nInsertHash;               // 0x70 ins_h
    unsigned int nHashSize;                 // 0x74 hash_size
};

// 0x0000000140BD9BA0
void sub_0000000140BD9BA0(DeflateState_140BD9BA0* s)
{
    unsigned n, m;
    unsigned short* p;
    unsigned int wsize = s->nWindowSize;
    n = s->nHashSize;
    p = &s->pHead[n];
    do
    {
        m = *--p;
        *p = (unsigned short)(m >= wsize ? m - wsize : 0);
    } while (--n);
    n = wsize;
    p = &s->pPrev[n];
    do
    {
        m = *--p;
        *p = (unsigned short)(m >= wsize ? m - wsize : 0);
    } while (--n);
}
