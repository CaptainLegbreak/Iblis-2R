#include <new>
#include <string.h>
#pragma pack(push,1)
struct Obj14051F060 {int n0,n4;Obj14051F060(); // 0x000000014051F060
 // iblis: differs constructor spelling models verified physical this-pointer initializer that returns its argument
};
struct Options_140874670 {
 unsigned long long n0;unsigned short n8;Obj14051F060 children[8];char pad4A[2];
 unsigned char bytes4C[2];unsigned char b4E,pad4F;void* p50;unsigned int n58;unsigned char b5C,pad5D[3];
 unsigned int n60,n64,n68;unsigned short n6C;unsigned char b6E,pad6F;unsigned int n70;
 char bytes74[10];char pad7E[10];void* p88;void* p90;void* p98;void* pA0;void* pA8;unsigned int nB0;char padB4[4];
 void* pB8;unsigned char nC0;char padC1[3];void* pC4;char padCC[4];void* pD0;unsigned int nD8;char padDC[4];void* pE0;int nE8;char padEC[4];unsigned char bytesF0[2];
};
#pragma pack(pop)
// non-original: explicit in-place field initialization preserves the packed option-state constructor ABI.
// 0x0000000140874670
Options_140874670* sub_0000000140874670(Options_140874670* p) {
 p->n0=0;p->n8=0;new(p->children) Obj14051F060[8];
 p->p50=nullptr;p->n58=0;p->b5C=0;p->n6C=0;p->b6E=0;
 p->bytes4C[0]=0;p->bytes4C[1]=2;p->b4E=1;p->n60=0x40101;p->n64=0x7FFFF00;p->n68=0x7000000;p->n70=0;
 memset(p->bytes74,0,10);memset(p->bytesF0,0,2);
 p->p88=nullptr;p->p90=nullptr;p->p98=nullptr;p->pA0=nullptr;p->pA8=nullptr;p->nB0=0;p->pB8=nullptr;
 p->pC4=nullptr;p->pD0=nullptr;p->nD8=0;p->pE0=nullptr;p->nC0=3;p->nE8=-1;
 return p;
}
