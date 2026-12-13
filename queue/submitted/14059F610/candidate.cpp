struct Entry_14059F610
{
    int aValues[19];            // 0x00
};

class List_14059F610
{
public:
    char pad00[0x38];           // 0x00
    Entry_14059F610* pBegin;    // 0x38
    Entry_14059F610* pEnd;      // 0x40

    void sub_000000014059F610(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x000000014059F610
void List_14059F610::sub_000000014059F610(unsigned long long nIndex)
{
    const Entry_14059F610 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
