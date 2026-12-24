#include <new>
#include <string.h>
#pragma pack(push,1)
struct Obj1404B0D30 {int n0,n4;Obj1404B0D30(); // 0x00000001404B0D30
 // iblis: differs constructor spelling models verified physical this-pointer initializer that returns its argument
};
struct State4C_140803430 {
 unsigned char bytes4C[2];unsigned char b4E,pad4F;void* p50;unsigned int n58;unsigned char b5C,pad5D[3];
 unsigned int n60,n64,n68;unsigned short n6C;unsigned char b6E,pad6F;
 State4C_140803430() : p50(nullptr), n58(0), b5C(0), n6C(0), b6E(0) {
  bytes4C[0]=0;bytes4C[1]=2;b4E=1;n60=0x40101;n64=0x7FFFF00;n68=0x7000000;
 }
};
struct Options_140803430 {
 unsigned long long n0;unsigned short n8;Obj1404B0D30 children[8];char pad4A[2];
 State4C_140803430 tState4C;unsigned int n70;
 char bytes74[10];char pad7E[10];
 void* p88;void* p90;void* p98;void* pA0;void* pA8;unsigned int nB0;char padB4[4];
 void* pB8;unsigned char nC0;char padC1[3];void* pC4;char padCC[4];void* pD0;unsigned int nD8;char padDC[4];void* pE0;int nE8;char padEC[4];
 unsigned char bytesF0[2];
 Options_140803430() : n0(0), n8(0) {
  n70=0;memset(bytes74,0,10);memset(bytesF0,0,2);
  p88=nullptr;p90=nullptr;p98=nullptr;pA0=nullptr;pA8=nullptr;nB0=0;pB8=nullptr;pC4=nullptr;pD0=nullptr;nD8=0;pE0=nullptr;
  nC0=3;nE8=-1;
 }
};
#pragma pack(pop)
// 0x0000000140803430
Options_140803430* sub_0000000140803430(Options_140803430* p) {
 return new (p) Options_140803430();
}
