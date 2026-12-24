#include <atomic>
struct State_140894BC0{char unk0[0xC8];std::atomic<unsigned char> nState;};
struct Source_140894BC0{char unk0[0x20];State_140894BC0* pState;char unk28[0x10];bool bSecond;char unk39[0x310-0x39];char first[0x2C0];char second[1]; bool IsReady()const{const State_140894BC0*p=pState;__assume(p!=nullptr);return p->nState==4;}};
struct Output_140894BC0{char first[24];char second[24];};
void sub_0000000140894810(void*,void*,void*,int,void*); // 0x0000000140894810
void sub_0000000140895FA0(void*,void*); // 0x0000000140895FA0
// 0x0000000140894BC0
void sub_0000000140894BC0(Output_140894BC0* pOut,Source_140894BC0* pSource,int nMode,void* pContext)
{
 while(!pSource->IsReady()){}
 sub_0000000140894810(pOut,pSource->first,pOut,nMode,pContext);
 if(pSource->bSecond){while(!pSource->IsReady()){}sub_0000000140894810(pOut,pSource->second,pOut->second,nMode,pContext);}
 else sub_0000000140895FA0(pOut->second,pOut);
}
