struct Array { 
    Array&sub_00000001402C7300(const Array&other);   // 0x00000001402C7300
char data[0x40]; };
struct Part_1402C7070 { char data[0x770 - 0x58]; };
void sub_00000001402C7070(Part_1402C7070* pThis, const Part_1402C7070* pFrom);   // 0x00000001402C7070

struct Object_140334FA0
{
    int aValues[6];                         // 0x000
    Array tFirst;                  // 0x018
    Part_1402C7070 tSecond;                 // 0x058
    bool bFlag;                             // 0x770
    int nA;                                 // 0x774
    int nB;                                 // 0x778
};

// Copy-assigns the object field by field.
// 0x0000000140334FA0
Object_140334FA0* sub_0000000140334FA0(Object_140334FA0* pThis, const Object_140334FA0* pFrom)
{
    pThis->aValues[0] = pFrom->aValues[0];
    pThis->aValues[1] = pFrom->aValues[1];
    pThis->aValues[2] = pFrom->aValues[2];
    pThis->aValues[3] = pFrom->aValues[3];
    pThis->aValues[4] = pFrom->aValues[4];
    pThis->aValues[5] = pFrom->aValues[5];
    (&pThis->tFirst)->sub_00000001402C7300(*(const Array*)(&pFrom->tFirst));
    sub_00000001402C7070(&pThis->tSecond, &pFrom->tSecond);
    pThis->bFlag = pFrom->bFlag;
    pThis->nA = pFrom->nA;
    pThis->nB = pFrom->nB;
    return pThis;
}
