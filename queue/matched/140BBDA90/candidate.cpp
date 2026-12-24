// Copy assignment of three strings (0x118 apart), each assigned only when it is not the same object.
struct String_140BBDA90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x108];                   // 0x10
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Record_140BBDA90
{
    String_140BBDA90 tFirst;                // 0x000
    String_140BBDA90 tSecond;               // 0x118
    String_140BBDA90 tThird;                // 0x230
};

inline void Assign_140BBDA90(String_140BBDA90* pThis, const String_140BBDA90* pOther)
{
    if (pThis != pOther)
        ((String_1400357E0*)pThis)->assign(pOther->pData, pOther->nSize);
}

// 0x0000000140BBDA90
Record_140BBDA90* sub_0000000140BBDA90(Record_140BBDA90* pThis, const Record_140BBDA90* pOther)
{
    Assign_140BBDA90(&pThis->tFirst, &pOther->tFirst);
    Assign_140BBDA90(&pThis->tSecond, &pOther->tSecond);
    Assign_140BBDA90(&pThis->tThird, &pOther->tThird);
    return pThis;
}
