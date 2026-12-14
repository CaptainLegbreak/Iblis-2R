// bzip2 bsW: flushes whole bytes from the bit buffer to the output, then appends the low n bits of v.
struct EState_140BE2EA0
{
    char aUnk00[0x50];
    unsigned char* zbits;                   // 0x50
    char aUnk58[0x1C];
    int numZ;                               // 0x74
    char aUnk78[0x208];
    unsigned int bsBuff;                    // 0x280
    int bsLive;                             // 0x284
};

// 0x0000000140BE2EA0
void sub_0000000140BE2EA0(EState_140BE2EA0* s, int n, unsigned int v)
{
    while (s->bsLive >= 8)
    {
        s->zbits[s->numZ] = (unsigned char)(s->bsBuff >> 24);
        s->numZ++;
        s->bsBuff <<= 8;
        s->bsLive -= 8;
    }
    s->bsBuff |= (v << (32 - s->bsLive - n));
    s->bsLive += n;
}
