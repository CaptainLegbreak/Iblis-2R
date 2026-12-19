#include <string.h>
struct ProtoString_1413B9650{char* pData;unsigned long long nSize;};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
struct Header_1413F24D0{unsigned long long n50;unsigned int n58;unsigned short n5C;unsigned char b5E;};
struct Message_1413F24D0{void* p0;char* pData;unsigned long long nSize;char unk18[0x18];unsigned int nFlags;unsigned int unk34;unsigned long long n38;ProtoString_1413B9650* p40;ProtoString_1413B9650* p48;Header_1413F24D0 header;ProtoString_1413B9650* p60;unsigned int n68;};
inline void ClearProtoString_1413B9650(ProtoString_1413B9650* p){p->pData[0]=0;p->nSize=0;}
// 0x00000001413F24D0
void sub_00000001413F24D0(Message_1413F24D0* pThis)
{
 unsigned int nBits=pThis->nFlags;auto pEmpty=g_0000000141DEAF58;
 if((unsigned char)nBits){memset(&pThis->header,0,14);pThis->n38=0;if(((unsigned char)(nBits>>1)&1) && pThis->p40!=pEmpty){ClearProtoString_1413B9650(pThis->p40);nBits=pThis->nFlags;}if(((unsigned char)(nBits>>2)&1) && pThis->p48!=pEmpty){ClearProtoString_1413B9650(pThis->p48);nBits=pThis->nFlags;}}
 if(nBits&0x700){pThis->n68=0;pThis->header.b5E=0;if(((unsigned char)(nBits>>10)&1) && pThis->p60!=pEmpty)ClearProtoString_1413B9650(pThis->p60);}
 memset(&pThis->nFlags,0,4);pThis->pData[0]=0;pThis->nSize=0;
}

