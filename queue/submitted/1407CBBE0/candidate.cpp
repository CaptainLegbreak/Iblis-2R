struct String_1407CBBE0
{
    char bFlag;
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x20];
    String_1407CBBE0();
};

// 0x00000001407CBBE0
String_1407CBBE0::String_1407CBBE0()
{
    bFlag = 0;
    pData = aBuffer;
    nSize = 0;
    nCapacity = 0x8000000000000020ull;
}
