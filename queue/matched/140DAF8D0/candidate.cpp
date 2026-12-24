// An adaptive model over 40 symbols: a 15-bit cumulative table and a count per symbol.
struct Coder_140DAE890
{
    char pad000[0x88];
    unsigned short aCumulative[41];         // 0x088
    unsigned short aCounts[40];             // 0x0DA
    char pad12A[2];
    unsigned int nTotal;                    // 0x12C
    unsigned int nPending;                  // 0x130
};
void sub_0000000140DAFB70(Coder_140DAE890* pCoder);   // 0x0000000140DAFB70

// Resets the model to a flat distribution.
// 0x0000000140DAF8D0
void sub_0000000140DAF8D0(Coder_140DAE890* pCoder)
{
    for (int i = 0; i < 41; ++i)
        pCoder->aCumulative[i] = (unsigned short)((i << 15) / 40);
    pCoder->nTotal = 0x400;
    pCoder->nPending = 0;
    for (int i = 0; i < 40; ++i)
        pCoder->aCounts[i] = 1;
    sub_0000000140DAFB70(pCoder);
}
