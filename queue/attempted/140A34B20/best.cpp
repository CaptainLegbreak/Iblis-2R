struct GraphicsCommandList_140A34B20
{
    virtual void Slot00();
};
struct CmdList_140A34B20
{
    unsigned char pad00[0x88];
    GraphicsCommandList_140A34B20* pCommandList;   // 0x88
};

int sub_0000000140A205A0(unsigned char nRate);   // 0x0000000140A205A0

static int Combiner_140A34B20(unsigned char n)
{
    switch (n)
    {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    default: return 4;
    }
}

// 0x0000000140A34B20
void sub_0000000140A34B20(CmdList_140A34B20* pThis, unsigned char nRate, const unsigned char* pCombiners)
{
    int nBase = sub_0000000140A205A0(nRate);
    int aCombiners[2];
    int* p = 0;
    if (pCombiners)
    {
        for (unsigned int i = 0; i < 2; ++i)
            aCombiners[i] = Combiner_140A34B20(pCombiners[i]);
        p = aCombiners;
    }
    typedef void (*SetShadingRate_140A34B20)(GraphicsCommandList_140A34B20*, int, const int*);
    (*(SetShadingRate_140A34B20*)(*(char**)pThis->pCommandList + 0x268))(pThis->pCommandList, nBase, p);
}
