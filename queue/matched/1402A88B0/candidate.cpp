struct D2Inner1402A88B0Strc
{
    char pad0x00[0x30];
    int nValue;                         // 0x30
};

struct D2Object1402A88B0Strc
{
    char pad0x00[0x38];
    D2Inner1402A88B0Strc* pInner;       // 0x38
};

void sub_00000001402A7610(D2Object1402A88B0Strc* pObject);   // 0x00000001402A7610

// 0x00000001402A88B0
void sub_00000001402A88B0(D2Object1402A88B0Strc* pObject)
{
    pObject->pInner->nValue = 0;
    sub_00000001402A7610(pObject);
}
