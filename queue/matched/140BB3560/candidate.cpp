struct String_1400357E0;
struct View_140488DA0;
struct View_140493180;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const View_140488DA0* pView);   // 0x0000000140488DA0
String_1400357E0* sub_0000000140493180(String_1400357E0* pString, const View_140493180* pView);   // 0x0000000140493180

struct Record_140BB3560
{
    char tFirst[0x58];                      // 0x000, a string
    char tSecond[0x98];                     // 0x058, a string
    unsigned long long nF0;                 // 0x0F0
    unsigned int nF8;                       // 0x0F8
    char padFC[4];
    unsigned long long n100;                // 0x100
    unsigned int n108;                      // 0x108
    unsigned int n10C;                      // 0x10C
    unsigned int n110;                      // 0x110
    unsigned int n114;                      // 0x114
    unsigned int n118;                      // 0x118
    unsigned int n11C;                      // 0x11C
    unsigned char b120;                     // 0x120
};

// Copy assignment: the two strings through their assign functions, then the plain fields.
// 0x0000000140BB3560
Record_140BB3560* sub_0000000140BB3560(Record_140BB3560* pThis, const Record_140BB3560* pOther)
{
    sub_0000000140488DA0(reinterpret_cast<String_1400357E0*>(pThis->tFirst), reinterpret_cast<const View_140488DA0*>(pOther->tFirst));
    sub_0000000140493180(reinterpret_cast<String_1400357E0*>(pThis->tSecond), reinterpret_cast<const View_140493180*>(pOther->tSecond));
    pThis->nF0 = pOther->nF0;
    pThis->nF8 = pOther->nF8;
    pThis->n100 = pOther->n100;
    pThis->n108 = pOther->n108;
    pThis->n10C = pOther->n10C;
    pThis->n110 = pOther->n110;
    pThis->n114 = pOther->n114;
    pThis->n118 = pOther->n118;
    pThis->n11C = pOther->n11C;
    pThis->b120 = pOther->b120;
    return pThis;
}
