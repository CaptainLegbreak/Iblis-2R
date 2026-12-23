#include <atomic>
struct State_1409061D0{char unk0[0xC8];std::atomic<unsigned char> nState;};
struct Source_1409061D0{char unk0[0x20];State_1409061D0* pState;char unk28[0x10];bool bSecond;char unk39[0x310-0x39];char first[0x2C0];char second[1]; bool IsReady()const{const State_1409061D0*p=pState;__assume(p!=nullptr);return p->nState==4;}};
struct Output_1409061D0{char first[24];char second[24];};
void sub_0000000140905E20(void*,void*,void*,int,void*); // 0x0000000140905E20
void sub_00000001409075C0(void*,void*); // 0x00000001409075C0
// 0x00000001409061D0
void sub_00000001409061D0(Output_1409061D0* pOut,Source_1409061D0* pSource,int nMode,void* pContext)
{
 while(!pSource->IsReady()){}
 sub_0000000140905E20(pOut,pSource->first,pOut,nMode,pContext);
 if(pSource->bSecond){while(!pSource->IsReady()){}sub_0000000140905E20(pOut,pSource->second,pOut->second,nMode,pContext);}
 else sub_00000001409075C0(pOut->second,pOut);
}
