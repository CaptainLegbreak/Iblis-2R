#include "D2Assert.h"
struct Row_1402838E0 { char data[16]; };
struct Matrix_1402838E0 { char unk[0x30]; Row_1402838E0 a[3],b[3],c[3]; };
// 0x00000001402838E0
Row_1402838E0* sub_00000001402838E0(Matrix_1402838E0* pMatrix,int nRow,int nGroup)
{
 Row_1402838E0* groups[3]={pMatrix->a,pMatrix->b,pMatrix->c};
 D2_ASSERT((unsigned int)nGroup<=2);
 D2_ASSERT((unsigned int)nRow<=2);
 return &groups[(unsigned int)nGroup][(unsigned int)nRow];
}

