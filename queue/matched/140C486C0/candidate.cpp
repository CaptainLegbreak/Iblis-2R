struct Part_140C486C0;

struct Panel_140C8F130
{
    char pad0[0x1A0];
    Part_140C486C0* pFirst;    // 0x1A8
    Part_140C486C0* pSecond;   // 0x1B0
    Part_140C486C0* pThird;    // 0x1B8
};

void sub_0000000140C8F130(Panel_140C8F130* pPanel);   // 0x0000000140C8F130
void sub_0000000140C4BF10(Part_140C486C0* pPart);   // 0x0000000140C4BF10

// 0x0000000140C486C0
void sub_0000000140C486C0(Panel_140C8F130* pObject)
{
    sub_0000000140C8F130(pObject);
    sub_0000000140C4BF10(pObject->pFirst);
    sub_0000000140C4BF10(pObject->pSecond);
    sub_0000000140C4BF10(pObject->pThird);
}
