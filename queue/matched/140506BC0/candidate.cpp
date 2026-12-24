void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs base routine, only this is passed

struct Object_14050E980
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
    void* p18;               // 0x18
    float f20;               // 0x20

    Object_14050E980(Object_14050E980& tFrom)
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
    ~Object_14050E980() { Member_14006EFD0((char*)&p8); }
};
Object_14050E980* sub_000000014050E980(Object_14050E980* pThis, Object_14050E980* pFrom);   // 0x000000014050E980

struct Owner_140506BC0
{
    char pad00[0x38];
    Object_14050E980* pBegin;   // 0x38
    Object_14050E980* pEnd;     // 0x40
};

// Removes element nIndex by moving the last element into its slot and popping the back.
// 0x0000000140506BC0
void sub_0000000140506BC0(Owner_140506BC0* pThis, unsigned long long nIndex)
{
    Object_14050E980 tLast(pThis->pEnd[-1]);
    sub_000000014050E980(&pThis->pBegin[nIndex], &tLast);
    pThis->pEnd[-1].~Object_14050E980();
    --pThis->pEnd;
}
