struct D2Buffer1409C4BC0Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18

    D2Buffer1409C4BC0Strc();
};

// 0x00000001409C4BC0
D2Buffer1409C4BC0Strc::D2Buffer1409C4BC0Strc()
    : pData(aInline), nSize(0), nCapacity(0x8000000000000004ull)
{
}
