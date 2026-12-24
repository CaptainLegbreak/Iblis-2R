struct D2Buffer140951F70Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18

    D2Buffer140951F70Strc();
};

// 0x0000000140951F70
D2Buffer140951F70Strc::D2Buffer140951F70Strc()
    : pData(aInline), nSize(0), nCapacity(0x8000000000000004ull)
{
}
