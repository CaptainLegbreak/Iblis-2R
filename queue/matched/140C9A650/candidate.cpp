struct sub_0000000140C9A650_Temp
{
    sub_0000000140C9A650_Temp() {}

    void* p00; void* p08; void* p10; void* p18; void* p20; void* p28;
    void* p30; void* p38; void* p40; void* p48; void* p50; void* p58;
};

sub_0000000140C9A650_Temp sub_0000000140CA29C0(void* pArg2, void* pArg3, void* pObject);   // 0x0000000140CA29C0
void PushBack(void* pList, const sub_0000000140C9A650_Temp& tItem);   // 0x0000000140C9BC50

// 0x0000000140C9A650
void sub_0000000140C9A650(char* pObject, void* pArg2, void* pArg3)
{
    PushBack(pObject + 0x48, sub_0000000140CA29C0(pArg2, pArg3, pObject));
}
