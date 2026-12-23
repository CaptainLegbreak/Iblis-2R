// Copy assignment of three strings (0x118 apart), each assigned only when it is not the same object.
struct String_140C38AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x108];                   // 0x10
};
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Record_140C38AC0
{
    String_140C38AC0 tFirst;                // 0x000
    String_140C38AC0 tSecond;               // 0x118
    String_140C38AC0 tThird;                // 0x230
};

inline void Assign_140C38AC0(String_140C38AC0* pThis, const String_140C38AC0* pOther)
{
    if (pThis != pOther)
        ((String_140035890*)pThis)->assign(pOther->pData, pOther->nSize);
}

// 0x0000000140C38AC0
Record_140C38AC0* sub_0000000140C38AC0(Record_140C38AC0* pThis, const Record_140C38AC0* pOther)
{
    Assign_140C38AC0(&pThis->tFirst, &pOther->tFirst);
    Assign_140C38AC0(&pThis->tSecond, &pOther->tSecond);
    Assign_140C38AC0(&pThis->tThird, &pOther->tThird);
    return pThis;
}
