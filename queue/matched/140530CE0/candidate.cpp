struct Entry_140530CE0
{
    int aValues[19];            // 0x00
};

class List_140530CE0
{
public:
    char pad00[0x38];           // 0x00
    Entry_140530CE0* pBegin;    // 0x38
    Entry_140530CE0* pEnd;      // 0x40

    void sub_0000000140530CE0(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x0000000140530CE0
void List_140530CE0::sub_0000000140530CE0(unsigned long long nIndex)
{
    const Entry_140530CE0 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
