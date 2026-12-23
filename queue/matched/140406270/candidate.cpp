struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game,int type,int id);   // 0x00000001403772D0

// 0x0000000140406270
void sub_0000000140406270(char* pThis, const int* pA, const int* pB)
{
    sub_00000001403772D0((D2GameStrc*)(*(void**)(pThis + 8)), *pB, *pA);
}
