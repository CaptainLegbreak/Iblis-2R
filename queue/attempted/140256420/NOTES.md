
## 2r-lanes0709-esk (esk), 2026-12-16 20:31:13

Identified STATLIST_CopyStatsOfId, Codex00626110 / D2MOO D2Common_CopyStats_6FDB9C50; retail uses true lower_bound rather than classic early-equality binarysearch. PartialStatList base30/fullE8 flagsign selection produces originalSAR/AND B8 bias.258B initial indexed source,271B index+copied bound version,257B const-reference lower_bound key plus recomputedend; original244B. Current257 has right four home saves and ownerbaseRSI/dataRDI/countRBP, but buffer remainsR8 instead of being copiedR10, keyR10 insteadR9, upperboundR9 insteadR8; copying loop uses relative source-buffer induction instead of two absolute advancing pointers. Mutable/const nIndex inert. No code patch or SIMD/optimizer pragma. Current source preserves observed initial-index plus copied-count bound and proven packed stat-id extraction. Fullsource below.

```cpp
struct Stat {int packed,value;};
struct StatsArray {Stat* data;unsigned long long count;};
struct StatList {char pad00[0x1c];int flags;char pad20[0x10];StatsArray base;char pad40[0xa8];StatsArray full;};
inline int FindFirst(StatsArray* array,const int& packed){auto first=array->data;auto last=first+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->packed<packed)first=middle+1;else last=middle;}if(first==array->data+array->count)return -1;return int(first-array->data);}
// STATLIST_CopyStatsOfId, Codex00626110.
// 0x0000000140256420
int sub_0000000140256420(StatList* list,int stat,Stat* buffer,int max){if(!list)return 0;auto array=list->flags<0?&list->full:&list->base;const int index=FindFirst(array,stat<<16);if(index<0)return 0;int copied=0;auto p=&array->data[index];while((unsigned long long)(index+copied)<array->count){int packed=p->packed;if(((packed>>16)&0xffff)!=stat)return copied;if(copied>=max)return copied;buffer->packed=packed;buffer->value=p->value;++copied;++p;++buffer;}return copied;}

```
