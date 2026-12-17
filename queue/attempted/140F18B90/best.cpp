#include <algorithm>
struct Values_140F18B90{unsigned int* pData;unsigned int nWidth;};
struct Offset_140F18B90{unsigned int nUnused,nOffset;};
// 0x0000000140F18B90
void sub_0000000140F18B90(Values_140F18B90* pValues,const Offset_140F18B90* pOffsets,unsigned int* pOut,unsigned int nRows)
{
 unsigned int nWidth=pValues->nWidth;
 unsigned int* pEnd=pOut+(unsigned int)(nWidth*nRows);
 while(pOut<pEnd){unsigned int nOffset=(pOffsets++)->nOffset;unsigned long long i=0;std::generate_n(pOut,nWidth,[pValues,nOffset,&i](){unsigned int n=*(unsigned int*)((char*)pValues->pData+i)+nOffset;i+=4;return n;});pOut+=nWidth;}
}





