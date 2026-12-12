void* sub_000000014028DCD0(unsigned char nFlag, void* pFirst, void* pSecond, int nThird, int nFourth);   // 0x000000014028DCD0
struct sub_00000001402C15A0_Object { char pad[0x18]; void* pFirst; char pad2[0x28]; int nThird; int nFourth; };

// 0x00000001402C15A0
void* sub_00000001402C15A0(sub_00000001402C15A0_Object* pObject, bool bFlag, void* pSecond)
{
    return sub_000000014028DCD0(bFlag, pObject->pFirst, pSecond, pObject->nThird, pObject->nFourth);
}
