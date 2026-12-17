struct Entry_140538F80 { char data[0x88]; };
struct Vector_140538F80 { char unk0[0x38]; Entry_140538F80* pBegin; Entry_140538F80* pEnd; };
// 0x0000000140538F80
void sub_0000000140538F80(Vector_140538F80* pVector,unsigned long long nIndex)
{
 Entry_140538F80 temporary=pVector->pEnd[-1];
 pVector->pBegin[nIndex]=temporary;
 --pVector->pEnd;
}
