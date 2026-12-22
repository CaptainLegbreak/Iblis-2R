struct Coder_140E32B60;
void sub_0000000140E33BA0(Coder_140E32B60* pCoder);   // 0x0000000140E33BA0

// An adaptive model over 21 symbols: a 15-bit cumulative table and a count per symbol.
struct Model_140E32B60
{
    char pad00[0x88];
    unsigned short aCumulative[22];         // 0x88
    unsigned short aCounts[21];             // 0xB4
    char padDE[2];
    unsigned long long nTotal;              // 0xE0
};
void sub_0000000140E34220(Model_140E32B60* pModel);   // 0x0000000140E34220

struct Coder_140E32B60
{
    char aData[0x1D4];
};
struct Decoder_140E32B60
{
    Coder_140E32B60 aCoders[4];             // 0x000
    Model_140E32B60 tModel;                 // 0x750
};

// Resets the four coders, then the model to a flat distribution.
// 0x0000000140E32B60
void sub_0000000140E32B60(Decoder_140E32B60* pThis)
{
    for (int i = 0; i < 4; ++i)
        sub_0000000140E33BA0(&pThis->aCoders[i]);
    Model_140E32B60* pModel = &pThis->tModel;
    for (int i = 0; i < 22; ++i)
        pModel->aCumulative[i] = (unsigned short)((i << 15) / 21);
    pModel->nTotal = 0x400;
    for (int i = 0; i < 21; ++i)
        pModel->aCounts[i] = 1;
    sub_0000000140E34220(pModel);
}
