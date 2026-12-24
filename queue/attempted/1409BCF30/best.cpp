namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001409AD990
__declspec(noinline) int sub_00000001409AD990(unsigned char nType)
{
    switch (nType)
    {
    case 0:
        return 0;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 9:
        return 9;
    case 10:
        return 10;
    default:
        __assume(0);
    }
}
}

struct GraphicsCommandList_1409BCF30
{
    virtual void Slot00();
};
struct CmdList_1409BCF30
{
    unsigned char pad00[0x88];
    GraphicsCommandList_1409BCF30* pCommandList;   // 0x88
};


static int Combiner_1409BCF30(unsigned char n)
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

// 0x00000001409BCF30
void sub_00000001409BCF30(CmdList_1409BCF30* pThis, unsigned char nRate, const unsigned char* pCombiners)
{
    int nBase = sub_00000001409AD990(nRate);
    int aCombiners[2];
    int* p = 0;
    if (pCombiners)
    {
        int* pDest = aCombiners;
        for (unsigned int i = 0; i < 2; ++i)
            *pDest++ = Combiner_1409BCF30(*pCombiners++);
        p = aCombiners;
    }
    typedef void (*SetShadingRate_1409BCF30)(GraphicsCommandList_1409BCF30*, int, const int*);
    (*(SetShadingRate_1409BCF30*)(*(char**)pThis->pCommandList + 0x268))(pThis->pCommandList, nBase, p);
}
