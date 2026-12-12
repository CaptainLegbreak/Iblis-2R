struct D2UnkState1404F0980
{
    char pad00000[0x20038];
    int nState;                     // 0x20038
};

// 0x00000001404F0980
void sub_00000001404F0980(D2UnkState1404F0980* pThis)
{
    if (pThis->nState == 0)
    {
        pThis->nState = 2;
    }
}
