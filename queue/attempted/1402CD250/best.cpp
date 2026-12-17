#include "D2Assert.h"
struct Row_1402CD250 { char data[16]; };
struct Matrix_1402CD250 { char unk[0x30]; Row_1402CD250 a[3],b[3],c[3]; };
// 0x00000001402CD250
Row_1402CD250* sub_00000001402CD250(Matrix_1402CD250* pMatrix,int nRow,int nGroup)
{
 Row_1402CD250* groups[3]={pMatrix->a,pMatrix->b,pMatrix->c};
 D2_ASSERT((unsigned int)nGroup<=2);
 D2_ASSERT((unsigned int)nRow<=2);
 return &groups[(unsigned int)nGroup][(unsigned int)nRow];
}

