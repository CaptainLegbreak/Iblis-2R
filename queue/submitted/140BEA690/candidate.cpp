struct Record_140BEA690
{
    unsigned long long nId;     // 0x000
    int nValue;                 // 0x008
    char szFirst[256];          // 0x00C
    char szSecond[256];         // 0x10C
    int aValues[8];             // 0x20C

    Record_140BEA690();
};

// 0x0000000140BEA690
Record_140BEA690::Record_140BEA690()
{
    nId = 0;
    nValue = 0;
    for (int i = 0; i < 8; ++i)
        aValues[i] = 0;
    szFirst[0] = 0;
    szSecond[0] = 0;
}
