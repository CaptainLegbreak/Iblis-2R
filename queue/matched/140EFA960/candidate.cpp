struct Panel_140EFA960
{
    char _pad000[0x158];
    char tFirst[0x10];              // 0x158
    int nValue;                     // 0x168
    char _pad16C[0x1D8 - 0x16C];
    char tSecond[0x10];             // 0x1D8
    int nSavedValue;                // 0x1E8

    void sub_0000000140EFABB0(void* pState);   // 0x0000000140EFABB0
    bool sub_0000000140EFA960();
};

// 0x0000000140EFA960
bool Panel_140EFA960::sub_0000000140EFA960()
{
    nSavedValue = nValue;
    sub_0000000140EFABB0(tFirst);
    sub_0000000140EFABB0(tSecond);
    return true;
}
