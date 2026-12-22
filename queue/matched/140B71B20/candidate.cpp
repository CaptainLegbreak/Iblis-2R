#include <intrin.h>

// Two tables of 1090 40-bit big-endian values guarded by a state word: 2 while an entry is being written, 1 after.
struct Table_140B71B20
{
    volatile int nState;                    // 0x00
    char pad04[4];
    unsigned int nIndex;                    // 0x08
    char pad0C[4];
    unsigned long long nOldSecond;          // 0x10
    unsigned long long nOldFirst;           // 0x18
    unsigned char aFirst[1090][5];         // 0x20
    unsigned char aSecond[1090][5];        // 0x156A
};

inline unsigned long long Read40_140B71B20(const unsigned char* p)
{
    unsigned long long n = 0;
    for (unsigned int i = 0; i < 5; ++i)
        n = (n << 8) | p[i];
    return n;
}

inline void Write40_140B71B20(unsigned char* p, unsigned long long n)
{
    for (int i = 4; i >= 0; --i)
    {
        p[i] = (unsigned char)n;
        n >>= 8;
    }
}

// Replaces entry nIndex of both tables, keeping the old values and flagging the write in progress.
// 0x0000000140B71B20
void sub_0000000140B71B20(Table_140B71B20* pTable, unsigned int nIndex, unsigned long long nSecond, unsigned long long nFirst)
{
    pTable->nIndex = nIndex;
    pTable->nOldSecond = Read40_140B71B20(pTable->aSecond[nIndex]);
    pTable->nOldFirst = Read40_140B71B20(pTable->aFirst[nIndex]);
    _mm_mfence();
    pTable->nState = 2;
    _mm_mfence();
    Write40_140B71B20(pTable->aFirst[nIndex], nFirst);
    Write40_140B71B20(pTable->aSecond[nIndex], nSecond);
    _mm_mfence();
    pTable->nState = 1;
    _mm_mfence();
}
