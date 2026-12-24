// A string with its text pointer at +0x00 and its length at +0x08 (0x28 bytes with its inline buffer).
struct String_140BBC5D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char _unk0x10[0x18];                    // 0x10
};
void sub_00000001400648B0(String_140BBC5D0* pString, const char* szText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the string is typed here

struct Record_140BBC5D0
{
    String_140BBC5D0 tFirst;                // 0x00
    String_140BBC5D0 tSecond;               // 0x28
    String_140BBC5D0 tThird;                // 0x50
    int n78;                                // 0x78
    char _unk0x7C[0x04];                    // 0x7C
    String_140BBC5D0 tFourth;               // 0x80
};

// Copy assignment: assigns the four strings and the int at +0x78.
// 0x0000000140BBC5D0
Record_140BBC5D0* sub_0000000140BBC5D0(Record_140BBC5D0* pThis, const Record_140BBC5D0* pOther)
{
    sub_00000001400648B0(&pThis->tFirst, pOther->tFirst.pData, pOther->tFirst.nSize);
    sub_00000001400648B0(&pThis->tSecond, pOther->tSecond.pData, pOther->tSecond.nSize);
    sub_00000001400648B0(&pThis->tThird, pOther->tThird.pData, pOther->tThird.nSize);
    pThis->n78 = pOther->n78;
    sub_00000001400648B0(&pThis->tFourth, pOther->tFourth.pData, pOther->tFourth.nSize);
    return pThis;
}
