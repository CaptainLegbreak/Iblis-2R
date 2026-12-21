void Member_140079D20(char* pThis);   // 0x0000000140085E30
// iblis: differs base routine, only this is passed

struct Object_14057D390
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
    void* p18;               // 0x18
    float f20;               // 0x20

    Object_14057D390(Object_14057D390& tFrom)
    {
        float fValue = tFrom.f20;
        p0 = tFrom.p0;
        p8 = tFrom.p8;
        p18 = tFrom.p18;
        p10 = tFrom.p10;
        tFrom.p18 = 0;
        tFrom.p10 = 0;
        f20 = fValue;
    }
    ~Object_14057D390() { Member_140079D20((char*)&p8); }
};
Object_14057D390* sub_000000014057D390(Object_14057D390* pThis, Object_14057D390* pFrom);   // 0x000000014057D390

struct Owner_1405755D0
{
    char pad00[0x38];
    Object_14057D390* pBegin;   // 0x38
    Object_14057D390* pEnd;     // 0x40
};

// Removes element nIndex by moving the last element into its slot and popping the back.
// 0x00000001405755D0
void sub_00000001405755D0(Owner_1405755D0* pThis, unsigned long long nIndex)
{
    Object_14057D390 tLast(pThis->pEnd[-1]);
    sub_000000014057D390(&pThis->pBegin[nIndex], &tLast);
    pThis->pEnd[-1].~Object_14057D390();
    --pThis->pEnd;
}
