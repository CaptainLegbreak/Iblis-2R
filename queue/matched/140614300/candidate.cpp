struct Range_140614300
{
    void* pBegin;
    void* pEnd;
};

void sub_00000001406172E0(char* pThis, int nFlags);   // 0x00000001406172E0
void sub_0000000140615720(char* pThis, char* pData, bool bForce);   // 0x0000000140615720
void* sub_00000001404793F0(Range_140614300* pRange, int nCount);   // 0x00000001404793F0

struct Object_140614300
{
    char aUnk000[0x558];
    Range_140614300 tRange;                 // 0x558
    char aUnk568[0x580 - 0x568];
    void* pResult;                          // 0x580
    char aUnk588[0xE44 - 0x588];
    char aData[0x1244 - 0xE44];             // 0xE44
    int nCount;                             // 0x1244
};

// 0x0000000140614300
void sub_0000000140614300(Object_140614300* pThis)
{
    sub_00000001406172E0(reinterpret_cast<char*>(pThis), 0);
    sub_0000000140615720(reinterpret_cast<char*>(pThis), pThis->aData, true);
    Range_140614300 tRange;
    tRange.pBegin = pThis->tRange.pBegin;
    tRange.pEnd = pThis->tRange.pEnd;
    pThis->pResult = sub_00000001404793F0(&tRange, pThis->nCount);
}
