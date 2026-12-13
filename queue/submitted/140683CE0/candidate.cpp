struct Range_140683CE0
{
    void* pBegin;
    void* pEnd;
};

void sub_0000000140686CC0(char* pThis, int nFlags);   // 0x0000000140686CC0
void sub_0000000140685100(char* pThis, char* pData, bool bForce);   // 0x0000000140685100
void* sub_00000001404C5370(Range_140683CE0* pRange, int nCount);   // 0x00000001404C5370

struct Object_140683CE0
{
    char aUnk000[0x558];
    Range_140683CE0 tRange;                 // 0x558
    char aUnk568[0x580 - 0x568];
    void* pResult;                          // 0x580
    char aUnk588[0xE44 - 0x588];
    char aData[0x1244 - 0xE44];             // 0xE44
    int nCount;                             // 0x1244
};

// 0x0000000140683CE0
void sub_0000000140683CE0(Object_140683CE0* pThis)
{
    sub_0000000140686CC0(reinterpret_cast<char*>(pThis), 0);
    sub_0000000140685100(reinterpret_cast<char*>(pThis), pThis->aData, true);
    Range_140683CE0 tRange;
    tRange.pBegin = pThis->tRange.pBegin;
    tRange.pEnd = pThis->tRange.pEnd;
    pThis->pResult = sub_00000001404C5370(&tRange, pThis->nCount);
}
