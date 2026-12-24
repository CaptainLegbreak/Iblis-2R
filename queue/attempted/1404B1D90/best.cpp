// A pair of flags; 0x1404B3650 is its (out-of-line) default constructor.
struct sub_00000001404B3650_Flags
{
    bool bFirst;
    bool bSecond;

    sub_00000001404B3650_Flags();   // 0x00000001404B3650
    // iblis: differs its constructor; verified as a function returning the object
    sub_00000001404B3650_Flags(bool bA, bool bB)
        : bFirst(bA), bSecond(bB)
    {
    }
};

// The interface whose slot 17 fills a list of supported pairs.
struct Source_1404B1D90
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void GetSupported(unsigned int* pOut, void* pFilter, unsigned int* pCount, sub_00000001404B3650_Flags* pList);
};

struct Device_1404B1D90
{
    char aUnk00[0x10];
    Source_1404B1D90* pSource;              // 0x10
};

struct FlagsList_1404B1D90
{
    sub_00000001404B3650_Flags* pData;      // 0x00
    unsigned int nCount;                    // 0x08
};

extern Device_1404B1D90* g_0000000141D26BC0;   // 0x0000000141D26BC0
extern void* g_0000000141E37328;               // 0x0000000141E37328
extern FlagsList_1404B1D90 g_0000000141C1C4C8; // 0x0000000141C1C4C8

// The first preferred pair the source supports; both flags clear when none is.
// 0x00000001404B1D90
sub_00000001404B3650_Flags sub_00000001404B1D90()
{
    Source_1404B1D90* pSource = g_0000000141D26BC0->pSource;
    void* pFilter = g_0000000141E37328;
    const sub_00000001404B3650_Flags* pPreferred = g_0000000141C1C4C8.pData;
    unsigned int nPreferred = g_0000000141C1C4C8.nCount;
    sub_00000001404B3650_Flags aSupported[64];
    unsigned int nOut;
    unsigned int nSupported = 64;
    pSource->GetSupported(&nOut, pFilter, &nSupported, aSupported);
    for (unsigned int i = 0; i < nPreferred; ++i)
    {
        sub_00000001404B3650_Flags tWanted = pPreferred[i];
        for (unsigned int j = 0; j < nSupported; ++j)
        {
            if (tWanted.bFirst == aSupported[j].bFirst && tWanted.bSecond == aSupported[j].bSecond)
                return tWanted;
        }
    }
    return sub_00000001404B3650_Flags(false, false);
}
