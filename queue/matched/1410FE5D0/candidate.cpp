struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_1410FE5D0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char aUnknown10[0x18];
};

inline void Assign_1410FE5D0(String_1410FE5D0* pTarget, const String_1410FE5D0* pSource)
{
    sub_000000014005CDA0((String_140035890*)pTarget, (const char*)pSource->pData, pSource->nSize);
}

struct Record_1410FE5D0
{
    String_1410FE5D0 tFirst;        // 0x00
    String_1410FE5D0 tSecond;       // 0x28
    String_1410FE5D0 tThird;        // 0x50
    int nValue;                     // 0x78
    String_1410FE5D0 tFourth;       // 0x80
};

// Copy-assigns the record: its four strings and the value between them.
// 0x00000001410FE5D0
Record_1410FE5D0* sub_00000001410FE5D0(Record_1410FE5D0* pThis, const Record_1410FE5D0* pOther)
{
    Assign_1410FE5D0(&pThis->tFirst, &pOther->tFirst);
    Assign_1410FE5D0(&pThis->tSecond, &pOther->tSecond);
    Assign_1410FE5D0(&pThis->tThird, &pOther->tThird);
    pThis->nValue = pOther->nValue;
    Assign_1410FE5D0(&pThis->tFourth, &pOther->tFourth);
    return pThis;
}
