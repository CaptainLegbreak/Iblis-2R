#include <string.h>
struct Entry_14077DE40 {void* aValues[3];};
struct EntryArray_14077DE40 {Entry_14077DE40* pData;unsigned nSize,nCapacity;};
struct Context_14077DE40 {char aUnknown00[0x10];EntryArray_14077DE40 tEntries;};
struct Owner_14077DE40 {char aUnknown00[0x28];Context_14077DE40* pContext;};
extern Owner_14077DE40* g_0000000141CFAEF8; // 0x0000000141CFAEF8
struct Array_140775090 {void* pData;unsigned nSize,nCapacity;};
bool sub_0000000140775090(Array_140775090*,unsigned); // 0x0000000140775090
struct Node_14077DD30 {char pad00[0x10];int firstIndex,secondIndex;unsigned unused18,nBase;Array_140775090 references;Array_140775090 combined;};
extern int g_0000000141C48F60; // 0x0000000141C48F60
inline void CopyReferences_14077DED0(Array_140775090* p,const Array_140775090* q){if(q!=p){auto data=q->pData;auto dest=p->pData;unsigned n=q->nSize;if(data!=dest){p->nSize=0;if(data && n){if(n>p->nCapacity){if(!sub_0000000140775090(p,n))return;dest=p->pData;}p->nSize=n;memcpy(dest,data,(unsigned long long)n*8);}}}}
inline void AppendReferences_14077DED0(Array_140775090* p,const Array_140775090* q){if(q->nSize){unsigned count=p->nSize+q->nSize;if(count>p->nCapacity && !sub_0000000140775090(p,count))return;auto dest=(Node_14077DD30**)p->pData+p->nSize;auto src=(Node_14077DD30**)q->pData;auto end=dest+q->nSize;
 // non-original: explicit address delta preserves the observed forward-copy loop.
 unsigned long long delta=(unsigned long long)src-(unsigned long long)dest;while(dest<end){if(dest)*dest=*(Node_14077DD30**)((unsigned long long)dest+delta);++dest;}p->nSize+=q->nSize;}}
// Combines reference lists and resolves inherited index offsets for the first node.
// 0x000000014077DED0
Node_14077DD30* sub_000000014077DED0(){auto ctx=g_0000000141CFAEF8->pContext;auto entries=ctx->tEntries.pData;auto p=(Node_14077DD30*)entries[0].aValues[0];if(p){Node_14077DD30* previous;if(ctx->tEntries.nSize>1){previous=(Node_14077DD30*)entries[1].aValues[0];if(previous)CopyReferences_14077DED0(&p->combined,&previous->combined);}else previous=nullptr;unsigned old=p->combined.nSize;p->nBase=old;AppendReferences_14077DED0(&p->combined,&p->references);for(unsigned i=old;i<p->combined.nSize;++i){auto n=((Node_14077DD30**)p->combined.pData)[i];n->references.nSize=i;}if(p->firstIndex!=g_0000000141C48F60)p->firstIndex+=p->nBase;else if(previous)p->firstIndex=previous->firstIndex;if(p->secondIndex!=g_0000000141C48F60)p->secondIndex+=p->nBase;else if(previous)p->secondIndex=previous->secondIndex;}return p;}
