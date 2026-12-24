struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_14107A130
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char aUnknown10[0x18];
};

inline void Assign_14107A130(String_14107A130* pTarget, const String_14107A130* pSource)
{
    sub_000000014005CDB0((String_1400357E0*)pTarget, (const char*)pSource->pData, pSource->nSize);
}

struct Record_14107A130
{
    String_14107A130 tFirst;        // 0x00
    String_14107A130 tSecond;       // 0x28
    String_14107A130 tThird;        // 0x50
    int nValue;                     // 0x78
    String_14107A130 tFourth;       // 0x80
};

// Copy-assigns the record: its four strings and the value between them.
// 0x000000014107A130
Record_14107A130* sub_000000014107A130(Record_14107A130* pThis, const Record_14107A130* pOther)
{
    Assign_14107A130(&pThis->tFirst, &pOther->tFirst);
    Assign_14107A130(&pThis->tSecond, &pOther->tSecond);
    Assign_14107A130(&pThis->tThird, &pOther->tThird);
    pThis->nValue = pOther->nValue;
    Assign_14107A130(&pThis->tFourth, &pOther->tFourth);
    return pThis;
}
