// 0x0000000140E32CA0  reset four 300-symbol frequency models (264 symbols share 32732 evenly, the last 36 get one
// each; every count back to 1) and rebuild their tables, then reset what follows them
struct Model_140E33D50
{
    unsigned short aLookup[0x204];          // 0x000
    unsigned short aCumulative[301];        // 0x408
    unsigned short aCounts[300];            // 0x662
    char _unk0x8BA[0x2];
    int nIncrement;                         // 0x8BC
    int bCosts;                             // 0x8C0
    unsigned int aCosts[300];               // 0x8C4
};
void sub_0000000140E33D50(Model_140E33D50* pModel);   // 0x0000000140E33D50

struct Decoder_140E32B60;
void sub_0000000140E32B60(Decoder_140E32B60* pThis);   // 0x0000000140E32B60

struct Models_140E32CA0
{
    Model_140E33D50 aModels[4];             // 0x0000
    char aTail[1];                          // 0x35D0
};

// 0x0000000140E32CA0
void sub_0000000140E32CA0(Models_140E32CA0* pModels)
{
    for (int m = 0; m < 4; ++m)
    {
        Model_140E33D50* pModel = &pModels->aModels[m];
        for (unsigned int i = 0; i < 264; ++i)
            pModel->aCumulative[i] = static_cast<unsigned short>(i * 32732 / 264);
        for (unsigned int i = 264; i <= 300; ++i)
            pModel->aCumulative[i] = static_cast<unsigned short>(32468 + i);
        pModel->nIncrement = 0x400;
        for (int i = 0; i < 300; ++i)
            pModel->aCounts[i] = 1;
        pModel->bCosts = 0;
        sub_0000000140E33D50(pModel);
    }
    sub_0000000140E32B60(reinterpret_cast<Decoder_140E32B60*>(pModels->aTail));
}
