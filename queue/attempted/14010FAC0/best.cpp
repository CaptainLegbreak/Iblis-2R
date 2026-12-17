#include <algorithm>
using Size=unsigned long long;
#pragma pack(push,1)
struct Record_1400AB780{char prefix[0x97];unsigned char enterDelay,exitDelay;char gap99[0x22];int nLinked;char gapBF[8];int nValue;char tailCB[0x6d];};
struct Queue_10FAC0{void*data;Size count;};
struct Context_10FAC0{int unknown0,index;unsigned unknown8;void*token;char gap14[0x10];int mode;char gap28[4];Queue_10FAC0*queue;char gap34[0x16];int reset;char gap4E[8];int active,previous,target;unsigned start,end;};
#pragma pack(pop)
struct DataTables_1400AB780{char prefix[0x518];Record_1400AB780*pRecords;int nRecords;};
extern Context_10FAC0**g_0000000141E122A0; // 0x0000000141E122A0
extern Size g_0000000141E122A8; // 0x0000000141E122A8
extern DataTables_1400AB780*g_0000000141E14C70; // 0x0000000141E14C70
extern char g_0000000141D6826A; // 0x0000000141D6826A
extern unsigned g_0000000141ECE2F8; // 0x0000000141ECE2F8
static __forceinline void SetMode_10FAC0(void*token,int mode){auto p=g_0000000141E122A0;auto end=p+g_0000000141E122A8;for(;p!=end;++p){if((*p)->token==token){(*p)->mode=mode;return;}}}
// Actual verified AB780 record-linking body, returning its selected record instead of reading fieldC7.
static inline Record_1400AB780*Record_10FAC0(int index){auto tables=g_0000000141E14C70;int count=tables->nRecords;if(!count)return nullptr;Record_1400AB780*record;if(index>=0&&index<count){record=&tables->pRecords[index];if(g_0000000141D6826A){int linked=record->nLinked;if(linked>0&&linked<count)record=&tables->pRecords[linked];}}else record=nullptr;return record;}
// non-original packed physical context view; R8 is an observed unused argument slot (duration is physically R9D), not an invented access or steering value. Original animation identity remains unestablished.
// 0x000000014010FAC0
void sub_000000014010FAC0(void*token,int mode,unsigned unusedPhysicalR8,unsigned duration){if(!token)return;auto first=g_0000000141E122A0;auto end=first+g_0000000141E122A8;
 auto it=std::find_if(first,end,[token](Context_10FAC0*p){return p->token==token;});if(it==end)return;auto context=*it;
 auto second=std::find_if(first,end,[token](Context_10FAC0*p){return p->token==token;});if(second!=end && (*second)->queue && (*second)->queue->count)return;
 auto record=Record_10FAC0(context->index);if(mode==255){unsigned minimum=record->enterDelay;if(minimum>duration)duration=minimum;}else if(!mode){unsigned minimum=record->exitDelay;if(minimum>duration)duration=minimum;}
 unsigned now=g_0000000141ECE2F8;if(context->active){if(mode==context->target && now+duration>=context->end)return;if(!context->target && mode)return;}
 if(!mode)context->reset=1;
 if(!duration){SetMode_10FAC0(token,mode);return;}
 context->previous=context->mode;context->end=now+duration;context->target=mode;context->start=now;context->active=1;
}
