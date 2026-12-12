struct sub_00000001408D1890Strc
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x40];

    sub_00000001408D1890Strc();
};

// 0x00000001408D1890
sub_00000001408D1890Strc::sub_00000001408D1890Strc()
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x8000000000000040;
}
