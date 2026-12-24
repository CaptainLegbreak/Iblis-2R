// Fresh-owner literal primary StatsEx1629 separate mutable index/count/pointer increments. Existing modern lower_bound retained.
struct Stat {int packed,value;};
struct StatsArray {Stat* data;unsigned long long count;};
struct StatList {char pad00[0x1c];int flags;char pad20[0x10];StatsArray base;char pad40[0x68];StatsArray full;};
inline int FindFirst(StatsArray* array,const int& packed){auto first=array->data;auto last=first+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->packed<packed)first=middle+1;else last=middle;}if(first==array->data+array->count)return -1;return int(first-array->data);}
// STATLIST_CopyStatsOfId, Codex00626110.
// 0x000000014020FC60
int sub_000000014020FC60(StatList* list,int stat,Stat* buffer,int max){if(!list)return 0;auto array=list->flags<0?&list->full:&list->base;int index=FindFirst(array,stat<<16);if(index<0)return 0;int copied=0;auto p=&array->data[index];while((unsigned long long)index<array->count){int packed=p->packed;if(((packed>>16)&0xffff)!=stat)return copied;if(copied>=max)return copied;buffer->packed=packed;buffer->value=p->value;++copied;++index;++p;++buffer;}return copied;}
