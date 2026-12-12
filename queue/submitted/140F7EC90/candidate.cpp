struct Panel_140F7EC90
{
    char _pad000[0x158];
    char tFirst[0x10];              // 0x158
    int nValue;                     // 0x168
    char _pad16C[0x1D8 - 0x16C];
    char tSecond[0x10];             // 0x1D8
    int nSavedValue;                // 0x1E8

    void sub_0000000140F7EEE0(void* pState);   // 0x0000000140F7EEE0
    bool sub_0000000140F7EC90();
};

// 0x0000000140F7EC90
bool Panel_140F7EC90::sub_0000000140F7EC90()
{
    nSavedValue = nValue;
    sub_0000000140F7EEE0(tFirst);
    sub_0000000140F7EEE0(tSecond);
    return true;
}
