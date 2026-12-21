namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140A205A0
__declspec(noinline) int sub_0000000140A205A0(unsigned char nType)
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

struct GraphicsCommandList_140A2FB40
{
    virtual void Slot00();
};
struct CmdList_140A2FB40
{
    unsigned char pad00[0x88];
    GraphicsCommandList_140A2FB40* pCommandList;   // 0x88
};


static int Combiner_140A2FB40(unsigned char n)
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

// 0x0000000140A2FB40
void sub_0000000140A2FB40(CmdList_140A2FB40* pThis, unsigned char nRate, const unsigned char* pCombiners)
{
    int nBase = sub_0000000140A205A0(nRate);
    int aCombiners[2];
    int* p = 0;
    if (pCombiners)
    {
        int* pDest = aCombiners;
        for (unsigned int i = 0; i < 2; ++i)
            *pDest++ = Combiner_140A2FB40(*pCombiners++);
        p = aCombiners;
    }
    typedef void (*SetShadingRate_140A2FB40)(GraphicsCommandList_140A2FB40*, int, const int*);
    (*(SetShadingRate_140A2FB40*)(*(char**)pThis->pCommandList + 0x268))(pThis->pCommandList, nBase, p);
}
