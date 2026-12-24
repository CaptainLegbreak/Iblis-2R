struct sub_0000000140860390Strc
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x40];

    sub_0000000140860390Strc();
};

// 0x0000000140860390
sub_0000000140860390Strc::sub_0000000140860390Strc()
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x8000000000000040;
}
