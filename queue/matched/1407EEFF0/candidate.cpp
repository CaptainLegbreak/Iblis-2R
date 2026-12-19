#include <string.h>
struct Entry_1407EEF60 {void* aValues[3];};
struct EntryArray_1407EEF60 {Entry_1407EEF60* pData;unsigned nSize,nCapacity;};
struct Context_1407EEF60 {char aUnknown00[0x10];EntryArray_1407EEF60 tEntries;};
struct Owner_1407EEF60 {char aUnknown00[0x28];Context_1407EEF60* pContext;};
extern Owner_1407EEF60* g_0000000141DEA108; // 0x0000000141DEA108
struct Array_1407E61B0 {void* pData;unsigned nSize,nCapacity;};
bool sub_00000001407E61B0(Array_1407E61B0*,unsigned); // 0x00000001407E61B0
struct Node_1407EEE50 {char pad00[0x10];int firstIndex,secondIndex;unsigned unused18,nBase;Array_1407E61B0 references;Array_1407E61B0 combined;};
extern int g_0000000141D38140; // 0x0000000141D38140
inline void CopyReferences_1407EEFF0(Array_1407E61B0* p,const Array_1407E61B0* q){if(q!=p){auto data=q->pData;auto dest=p->pData;unsigned n=q->nSize;if(data!=dest){p->nSize=0;if(data && n){if(n>p->nCapacity){if(!sub_00000001407E61B0(p,n))return;dest=p->pData;}p->nSize=n;memcpy(dest,data,(unsigned long long)n*8);}}}}
inline void AppendReferences_1407EEFF0(Array_1407E61B0* p,const Array_1407E61B0* q){if(q->nSize){unsigned count=p->nSize+q->nSize;if(count>p->nCapacity && !sub_00000001407E61B0(p,count))return;auto dest=(Node_1407EEE50**)p->pData+p->nSize;auto src=(Node_1407EEE50**)q->pData;auto end=dest+q->nSize;
 // non-original: explicit address delta preserves the observed forward-copy loop.
 unsigned long long delta=(unsigned long long)src-(unsigned long long)dest;while(dest<end){if(dest)*dest=*(Node_1407EEE50**)((unsigned long long)dest+delta);++dest;}p->nSize+=q->nSize;}}
// Combines reference lists and resolves inherited index offsets for the first node.
// 0x00000001407EEFF0
Node_1407EEE50* sub_00000001407EEFF0(){auto ctx=g_0000000141DEA108->pContext;auto entries=ctx->tEntries.pData;auto p=(Node_1407EEE50*)entries[0].aValues[0];if(p){Node_1407EEE50* previous;if(ctx->tEntries.nSize>1){previous=(Node_1407EEE50*)entries[1].aValues[0];if(previous)CopyReferences_1407EEFF0(&p->combined,&previous->combined);}else previous=nullptr;unsigned old=p->combined.nSize;p->nBase=old;AppendReferences_1407EEFF0(&p->combined,&p->references);for(unsigned i=old;i<p->combined.nSize;++i){auto n=((Node_1407EEE50**)p->combined.pData)[i];n->references.nSize=i;}if(p->firstIndex!=g_0000000141D38140)p->firstIndex+=p->nBase;else if(previous)p->firstIndex=previous->firstIndex;if(p->secondIndex!=g_0000000141D38140)p->secondIndex+=p->nBase;else if(previous)p->secondIndex=previous->secondIndex;}return p;}
