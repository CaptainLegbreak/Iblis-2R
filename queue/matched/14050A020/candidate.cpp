struct Entry_14050A020
{
    int aValues[21];            // 0x00
};

class List_14050A020
{
public:
    char pad00[0x38];           // 0x00
    Entry_14050A020* pBegin;    // 0x38
    Entry_14050A020* pEnd;      // 0x40

    void sub_000000014050A020(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x000000014050A020
void List_14050A020::sub_000000014050A020(unsigned long long nIndex)
{
    const Entry_14050A020 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
