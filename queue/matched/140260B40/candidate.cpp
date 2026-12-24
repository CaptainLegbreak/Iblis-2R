struct D2Inner140260B40Strc
{
    char pad0x00[0x30];
    int nValue;                         // 0x30
};

struct D2Object140260B40Strc
{
    char pad0x00[0x38];
    D2Inner140260B40Strc* pInner;       // 0x38
};

void sub_000000014025F8A0(D2Object140260B40Strc* pObject);   // 0x000000014025F8A0

// 0x0000000140260B40
void sub_0000000140260B40(D2Object140260B40Strc* pObject)
{
    pObject->pInner->nValue = 0;
    sub_000000014025F8A0(pObject);
}
