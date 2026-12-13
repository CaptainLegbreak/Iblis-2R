// A string with its text pointer at +0x00 and its length at +0x08 (0x28 bytes with its inline buffer).
struct String_140C375E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x18];                    // 0x10
};
void sub_0000000140069E00(String_140C375E0* pString, const char* szText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the string is typed here

struct Record_140C375E0
{
    String_140C375E0 tFirst;                // 0x00
    String_140C375E0 tSecond;               // 0x28
    String_140C375E0 tThird;                // 0x50
    int n78;                                // 0x78
    char _unk0x7C[0x04];                    // 0x7C
    String_140C375E0 tFourth;               // 0x80
};

// Copy assignment: assigns the four strings and the int at +0x78.
// 0x0000000140C375E0
Record_140C375E0* sub_0000000140C375E0(Record_140C375E0* pThis, const Record_140C375E0* pOther)
{
    sub_0000000140069E00(&pThis->tFirst, pOther->tFirst.pData, pOther->tFirst.nSize);
    sub_0000000140069E00(&pThis->tSecond, pOther->tSecond.pData, pOther->tSecond.nSize);
    sub_0000000140069E00(&pThis->tThird, pOther->tThird.pData, pOther->tThird.nSize);
    pThis->n78 = pOther->n78;
    sub_0000000140069E00(&pThis->tFourth, pOther->tFourth.pData, pOther->tFourth.nSize);
    return pThis;
}
