struct Entry_1404CA6E0 { char data[0x88]; };
struct Vector_1404CA6E0 { char unk0[0x38]; Entry_1404CA6E0* pBegin; Entry_1404CA6E0* pEnd; };
// 0x00000001404CA6E0
void sub_00000001404CA6E0(Vector_1404CA6E0* pVector,unsigned long long nIndex)
{
 Entry_1404CA6E0 temporary=pVector->pEnd[-1];
 pVector->pBegin[nIndex]=temporary;
 --pVector->pEnd;
}
