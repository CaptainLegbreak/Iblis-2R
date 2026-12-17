#include <intrin.h>
struct Shared_5306E0{char pad0[8];volatile long uses;};
struct Entry_5306E0{unsigned long long key,pad8;void*object;Shared_5306E0*rep;char pad20[0x20];};
struct Block_5306E0{void*pad0;Entry_5306E0*data;unsigned long long count;char pad18[0x30];};
struct Result_5306E0;struct Query_5306E0;struct Root_5306E0{char pad0[0x48];Block_5306E0*blocks;unsigned long long count;Result_5306E0 sub_00000001405306E0(Query_5306E0*);};
struct Query_5306E0{char pad0[0x90];unsigned long long key;};
struct Result_5306E0{void*object;Shared_5306E0*rep;};
// Non-original inferred translation lookup/weak-control prefix. Failed live-ref acquisition clears only object, matching native.
// 0x00000001405306E0
Result_5306E0 Root_5306E0::sub_00000001405306E0(Query_5306E0*query){auto p=this;Result_5306E0 result;auto out=&result;for(auto block=p->blocks,end=block+p->count;block!=end;++block){auto first=block->data;auto last=first+block->count;auto limit=last;if(first!=last){auto key=query->key;while(first!=last){auto middle=first+(last-first)/2;if(middle->key<key)first=middle+1;else last=middle;}if(first!=limit&&key>=first->key){auto rep=first->rep;auto object=first->object;out->object=object;out->rep=rep;if(rep){long old=rep->uses;while(old){long previous=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)old+1),old);if(previous==old)return result;old=previous;}out->object=nullptr;}return result;}}}out->rep=nullptr;out->object=nullptr;return result;}
