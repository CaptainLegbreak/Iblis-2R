struct alignas(16)Entry_140509620
{
    unsigned char aData[0x60];  // 0x00
};

class Array_140509620
{
public:
    char pad00[0x38];           // 0x00
    Entry_140509620* pBegin;     // 0x38
    Entry_140509620* pEnd;       // 0x40

    void sub_0000000140509620(unsigned long long nIndex);
};

// Moves the last entry into the given slot and drops the last.
// 0x0000000140509620
void Array_140509620::sub_0000000140509620(unsigned long long nIndex)
{
    const Entry_140509620 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
