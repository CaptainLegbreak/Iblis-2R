struct Entry_1405C91B0
{
    unsigned char aData[0x60];  // 0x00
};

class Array_1405C91B0
{
public:
    char pad00[0x38];           // 0x00
    Entry_1405C91B0* pBegin;     // 0x38
    Entry_1405C91B0* pEnd;       // 0x40

    void sub_00000001405C91B0(unsigned long long nIndex);
};

// Moves the last entry into the given slot and drops the last.
// 0x00000001405C91B0
void Array_1405C91B0::sub_00000001405C91B0(unsigned long long nIndex)
{
    const Entry_1405C91B0 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
