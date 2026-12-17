#include <cstring>
// Non-original minimal stat-list views; packed layer/stat constructor follows D2MOO.
union Key{struct{unsigned short layer,stat;};unsigned packed;};struct Entry{Key key;int value;};struct Array{Entry* data;unsigned long long count,capacity;};struct List{char pad[8];int type;char padC[0x10];int flags;char pad20[0x10];Array stats;};
Entry* sub_0000000140250C10(Array*,unsigned); // 0x0000000140250C10
void sub_0000000140252730(unsigned char,List*,unsigned,int,void*); // 0x0000000140252730
void sub_0000000140250DE0(unsigned char,List*,unsigned); // 0x0000000140250DE0
inline unsigned Pack(unsigned short stat,unsigned short layer){return ((unsigned)stat<<16)+layer;}
// 0x0000000140254950
void sub_0000000140254950(unsigned char version,List* list){if(!list)return;while(auto count=list->stats.count){auto data=list->stats.data;unsigned key=Pack(data->key.stat,data->key.layer);auto entry=sub_0000000140250C10(&list->stats,key);if(entry){int value=-entry->value;if(value){auto index=entry-data;auto position=data+index;memcpy(position,position+1,((data+count)-(position+1))*sizeof(Entry));--list->stats.count;sub_0000000140252730(version,list,key,value,nullptr);if(list->flags<0&&list->type==0)sub_0000000140250DE0(version,list,key);}}}}
