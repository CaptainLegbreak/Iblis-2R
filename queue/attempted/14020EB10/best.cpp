#include <cstring>
// Non-original minimal stat-list views; packed layer/stat constructor follows D2MOO.
union Key{struct{unsigned short layer,stat;};unsigned packed;};struct Entry{Key key;int value;};struct Array{Entry* data;unsigned long long count,capacity;};struct List{char pad[8];int type;char padC[0x10];int flags;char pad20[0x10];Array stats;};
Entry* sub_000000014020B870(Array*,unsigned); // 0x000000014020B870
void sub_000000014020D0C0(unsigned char,List*,unsigned,int,void*); // 0x000000014020D0C0
void sub_000000014020BA40(unsigned char,List*,unsigned); // 0x000000014020BA40
inline unsigned Pack(unsigned short stat,unsigned short layer){return ((unsigned)stat<<16)+layer;}
// 0x000000014020EB10
void sub_000000014020EB10(unsigned char version,List* list){if(!list)return;while(auto count=list->stats.count){auto data=list->stats.data;unsigned key=Pack(data->key.stat,data->key.layer);auto entry=sub_000000014020B870(&list->stats,key);if(entry){int value=-entry->value;if(value){auto index=entry-data;auto position=data+index;memcpy(position,position+1,((data+count)-(position+1))*sizeof(Entry));--list->stats.count;sub_000000014020D0C0(version,list,key,value,nullptr);if(list->flags<0&&list->type==0)sub_000000014020BA40(version,list,key);}}}}
