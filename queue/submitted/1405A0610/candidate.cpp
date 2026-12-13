// Removes entry nIndex by moving the last entry into its place and dropping the last slot (unordered erase).

struct Entry_00000001405A0610
{
    unsigned long long aData[13];
};

struct Owner_00000001405A0610
{
    unsigned char aUnknown00[0x38];
    Entry_00000001405A0610* pBegin;         // 0x38
    Entry_00000001405A0610* pEnd;           // 0x40
};

// 0x00000001405A0610
void sub_00000001405A0610(Owner_00000001405A0610* pThis, unsigned long long nIndex)
{
    Entry_00000001405A0610 tLast = pThis->pEnd[-1];
    pThis->pBegin[nIndex] = tLast;
    --pThis->pEnd;
}
