#include <cstring>
// Non-original partial stat-list and generic sorted-entry vector views.
struct Entry_14020B870{int key,value;};typedef Entry_14020B870 Entry;
struct Table_14020B870{Entry* data;unsigned long long count,capacity;void Erase(Entry* first,Entry* last){auto begin=data;auto end=begin+count;auto countErased=last-first;memcpy(first,last,(end-last)*sizeof(Entry));count-=countErased;}};typedef Table_14020B870 Array;
struct List{char pad[8];int type;char p[0x10];int flags;char gap[0x10];Array array;};
Entry_14020B870* sub_000000014020B870(Table_14020B870*,int); // 0x000000014020B870
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array,int key);   // 0x000000014020B8F0
struct StatList;
void sub_000000014020D0C0(unsigned char,StatList*,unsigned,int,void*);   // 0x000000014020D0C0
void sub_000000014020BA40(unsigned char,List*,unsigned); // 0x000000014020BA40
// 0x000000014020E4E0
void sub_000000014020E4E0(unsigned char version,List* list,int unused,int value,unsigned short layer,void* context){if(!list)return;int key=0xcc0000+layer;auto entry=sub_000000014020B870(&list->array,key);if(!entry){if(!value)return;entry=((Entry*)sub_000000014020B8F0((Table_14020B870*)&list->array, key));}int delta=value-entry->value;if(!delta)return;if(!value){auto index=entry-list->array.data;list->array.Erase(list->array.data+index,list->array.data+index+1);}else entry->value=value;sub_000000014020D0C0(version, (StatList*)list, key, delta, context);if(list->flags<0&&list->type==0)sub_000000014020BA40(version,list,key);}
