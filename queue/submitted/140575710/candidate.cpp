// Removes an element by moving the last element into its place and dropping the last.

struct Entry
{
    unsigned char aData[36];
};

struct Container
{
    unsigned char pad0[0x38];
    Entry* pBegin;
    Entry* pEnd;
};

// 0x0000000140575710
void sub_0000000140575710(Container* pContainer, unsigned long long nIndex)
{
    Entry tLast = pContainer->pEnd[-1];
    pContainer->pBegin[nIndex] = tLast;
    --pContainer->pEnd;
}
