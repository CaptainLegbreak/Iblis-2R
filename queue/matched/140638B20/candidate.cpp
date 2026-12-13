struct Entry_140638B20
{
    unsigned char aData[0x60];  // 0x00
};

class Array_140638B20
{
public:
    char pad00[0x38];           // 0x00
    Entry_140638B20* pBegin;     // 0x38
    Entry_140638B20* pEnd;       // 0x40

    void sub_0000000140638B20(unsigned long long nIndex);
};

// Moves the last entry into the given slot and drops the last.
// 0x0000000140638B20
void Array_140638B20::sub_0000000140638B20(unsigned long long nIndex)
{
    const Entry_140638B20 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
