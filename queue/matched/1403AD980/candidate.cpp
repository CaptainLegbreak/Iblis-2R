struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game,int type,int id);   // 0x000000014032BC80

// 0x00000001403AD980
void sub_00000001403AD980(char* pThis, const int* pA, const int* pB)
{
    sub_000000014032BC80((D2GameStrc*)(*(void**)(pThis + 8)), *pB, *pA);
}
