void sub_00000001405F51C0(int nHandle);   // 0x00000001405F51C0

struct Holder_1404E1D40
{
    char aPad000[0xE50];
    int nMain;              // 0xE50
    int aHandles[16];       // 0xE54
    int nCount;             // 0xE94
};

// Releases every handle in the list and the main handle, marking each slot empty (-1), then clears the count.
// 0x00000001404E1D40
void sub_00000001404E1D40(Holder_1404E1D40* pHolder)
{
    for (int& nHandle : pHolder->aHandles)
    {
        sub_00000001405F51C0(nHandle);
        nHandle = -1;
    }
    sub_00000001405F51C0(pHolder->nMain);
    pHolder->nMain = -1;
    pHolder->nCount = 0;
}
