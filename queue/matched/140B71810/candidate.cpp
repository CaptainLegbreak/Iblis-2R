// Two tables of 1090 40-bit big-endian values guarded by a state word: 2 while an entry is being written, 1 after.
struct Table_140B71B20
{
    int nState;                             // 0x00
    unsigned int nCount;                    // 0x04
    unsigned int nIndex;                    // 0x08
    char pad0C[4];
    unsigned long long nOldSecond;          // 0x10
    unsigned long long nOldFirst;           // 0x18
    unsigned char aFirst[1090][5];          // 0x20
    unsigned char aSecond[1090][5];         // 0x156A
};
struct Recorder_140B71C80;

void sub_0000000140B71B20(Table_140B71B20* pTable, unsigned int nIndex, unsigned long long nSecond, unsigned long long nFirst);   // 0x0000000140B71B20
void sub_0000000140B71C80(Recorder_140B71C80* pRecorder);   // 0x0000000140B71C80

inline unsigned long long Read40_140B71B20(const unsigned char* p)
{
    unsigned long long n = 0;
    for (unsigned int i = 0; i < 5; ++i)
        n = (n << 8) | p[i];
    return n;
}

// Takes the 0x1E0 units at nBlock << 30 out of the entry whose range (start and length) covers them; 0 when done, 14 when
// none does.
// 0x0000000140B71810
int sub_0000000140B71810(Table_140B71B20* pTable, unsigned int nBlock)
{
    unsigned long long nStart = (unsigned long long)nBlock << 30;
    if (pTable->nState == 2)
        sub_0000000140B71C80((Recorder_140B71C80*)pTable);
    if (pTable->nState == 1)
    {
        unsigned long long nEnd = nStart + 0x1E0;
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            unsigned long long nSecond = Read40_140B71B20(pTable->aSecond[i]);
            unsigned long long nFirst = Read40_140B71B20(pTable->aFirst[i]);
            unsigned long long nLimit = nSecond + nFirst;
            if (nSecond <= nStart && nLimit >= nEnd)
            {
                sub_0000000140B71B20(pTable, i, nEnd, nLimit - nEnd);
                return 0;
            }
        }
    }
    return 14;
}
