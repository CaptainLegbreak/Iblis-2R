// non-original: retain the observed64-byte aligned stack workspace; swizzle indices select the four initialized channels.
#include <cstring>
struct Value_140D8FA20{int pad;float v[4];};struct Owner_140D8FA20{void*pad;Value_140D8FA20*p;};
// 0x0000000140D8FA20
void sub_0000000140D8FA20(Owner_140D8FA20*o,void*,const float*scale,const float*offset,const int*index){auto p=o->p;__declspec(align(16)) float copy[16];memcpy(copy,p->v,sizeof(p->v));p->v[0]=copy[index[0]]*scale[0]+offset[0];p->v[1]=copy[index[1]]*scale[1]+offset[1];p->v[2]=copy[index[2]]*scale[2]+offset[2];p->v[3]=copy[index[3]]*scale[3]+offset[3];}
