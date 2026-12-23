#include <cstring>
// Non-original partial stat-list and generic sorted-entry vector views.
struct Entry_140250C10{int key,value;};typedef Entry_140250C10 Entry;
struct Table_140250C10{Entry* data;unsigned long long count,capacity;void Erase(Entry* first,Entry* last){auto begin=data;auto end=begin+count;auto countErased=last-first;memcpy(first,last,(end-last)*sizeof(Entry));count-=countErased;}};typedef Table_140250C10 Array;
struct List{char pad[8];int type;char p[0x10];int flags;char gap[0x10];Array array;};
Entry_140250C10* sub_0000000140250C10(Table_140250C10*,int); // 0x0000000140250C10
Entry_140250C10* sub_0000000140250C90(Table_140250C10* array,int key);   // 0x0000000140250C90
struct StatList;
void sub_0000000140252730(unsigned char,StatList*,unsigned,int,void*);   // 0x0000000140252730
void sub_0000000140250DE0(unsigned char,List*,unsigned); // 0x0000000140250DE0
// 0x0000000140254320
void sub_0000000140254320(unsigned char version,List* list,int unused,int value,unsigned short layer,void* context){if(!list)return;int key=0xcc0000+layer;auto entry=sub_0000000140250C10(&list->array,key);if(!entry){if(!value)return;entry=((Entry*)sub_0000000140250C90((Table_140250C10*)&list->array, key));}int delta=value-entry->value;if(!delta)return;if(!value){auto index=entry-list->array.data;list->array.Erase(list->array.data+index,list->array.data+index+1);}else entry->value=value;sub_0000000140252730(version, (StatList*)list, key, delta, context);if(list->flags<0&&list->type==0)sub_0000000140250DE0(version,list,key);}
