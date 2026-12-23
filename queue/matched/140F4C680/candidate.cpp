// non-original: volatile status reads retain the observed distinct status loads.

struct Block_14093C0B0{float aValues[6];};
__declspec(align(16))
extern Block_14093C0B0 g_0000000141F96560; // 0x0000000141F96560
struct Queue_140F6A190;
void sub_0000000140F6A190(Queue_140F6A190* pThis);   // 0x0000000140F6A190
struct State_140F4C680{char unknown0[0x78];};
struct Object_140F4C680{char unknown0[0x10];Block_14093C0B0 block;char unknown28[0x60-0x28];bool bReset;char unknown61[0xB8-0x61];int nB8,nWidth,nHeight;char unknownC4[0x144-0xC4];volatile int n144;char unknown148[0x1BC-0x148];volatile int n1BC;char unknown1C0[0x208-0x1C0];int n208;char unknown20C[0x23C-0x20C];volatile int n23C;State_140F4C680 states[2];char unknown330[8];unsigned int nIndex;};
void sub_0000000140F4CF40(Object_140F4C680*,bool); // 0x0000000140F4CF40
// 0x0000000140F4C680
bool sub_0000000140F4C680(Object_140F4C680* p){if(p->bReset)p->block=g_0000000141F96560;sub_0000000140F6A190((Queue_140F6A190*)&p->states[p->nIndex]);int state=p->n23C;if(!state)state=p->n144;if(!state)state=p->n1BC;if(state){if(!p->nB8){p->nWidth=1024;p->nHeight=2048;}return true;}if(p->n208!=state)sub_0000000140F4CF40(p,false);return false;}
