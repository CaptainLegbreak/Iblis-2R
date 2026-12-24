struct String_14075AEF0
{
    char bFlag;
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x20];
    String_14075AEF0();
};

// 0x000000014075AEF0
String_14075AEF0::String_14075AEF0()
{
    bFlag = 0;
    pData = aBuffer;
    nSize = 0;
    nCapacity = 0x8000000000000020ull;
}
