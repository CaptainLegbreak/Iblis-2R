struct Entry_140578A30
{
    int aValues[21];            // 0x00
};

class List_140578A30
{
public:
    char pad00[0x38];           // 0x00
    Entry_140578A30* pBegin;    // 0x38
    Entry_140578A30* pEnd;      // 0x40

    void sub_0000000140578A30(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x0000000140578A30
void List_140578A30::sub_0000000140578A30(unsigned long long nIndex)
{
    const Entry_140578A30 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
