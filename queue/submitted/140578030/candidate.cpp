struct alignas(16)Entry_140578030
{
    unsigned char aData[0x60];  // 0x00
};

class Array_140578030
{
public:
    char pad00[0x38];           // 0x00
    Entry_140578030* pBegin;     // 0x38
    Entry_140578030* pEnd;       // 0x40

    void sub_0000000140578030(unsigned long long nIndex);
};

// Moves the last entry into the given slot and drops the last.
// 0x0000000140578030
void Array_140578030::sub_0000000140578030(unsigned long long nIndex)
{
    const Entry_140578030 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
