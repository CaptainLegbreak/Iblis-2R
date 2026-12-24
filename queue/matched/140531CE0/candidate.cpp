// Removes entry nIndex by moving the last entry into its place and dropping the last slot (unordered erase).

struct Entry_0000000140531CE0
{
    unsigned long long aData[13];
};

struct Owner_0000000140531CE0
{
    unsigned char aUnknown00[0x38];
    Entry_0000000140531CE0* pBegin;         // 0x38
    Entry_0000000140531CE0* pEnd;           // 0x40
};

// 0x0000000140531CE0
void sub_0000000140531CE0(Owner_0000000140531CE0* pThis, unsigned long long nIndex)
{
    Entry_0000000140531CE0 tLast = pThis->pEnd[-1];
    pThis->pBegin[nIndex] = tLast;
    --pThis->pEnd;
}
