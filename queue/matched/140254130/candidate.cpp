#include <cstring>
struct Entry_140250C10 {unsigned packed;int value;};typedef Entry_140250C10 Stat;typedef Entry_140250C10 Entry;
struct Table_140250C10 {Entry* data;unsigned long long size;};typedef Table_140250C10 StatArray;typedef Table_140250C10 Array;
struct StatList {char pad00[8];int ownerType;char pad0C[0x10];int flags;char pad20[0x10];StatArray stats;};typedef StatList List;
Entry_140250C10* sub_0000000140250C10(Table_140250C10*,int); // 0x0000000140250C10
Entry_140250C10* sub_0000000140250C90(Table_140250C10* array,int key);   // 0x0000000140250C90
void sub_0000000140252730(unsigned char,StatList*,unsigned,int,void*); // 0x0000000140252730
void sub_0000000140250DE0(unsigned char,List*,unsigned); // 0x0000000140250DE0
inline void ShiftStats(Stat* first,Stat* last,Stat* destination){memcpy(destination,first,(last-first)*sizeof(Stat));}
inline void Remove(StatArray* a,Stat* p){auto index=p-a->data;auto at=a->data+index;ShiftStats(at+1,a->data+a->size,at);--a->size;}
// D2MOO STATLIST_AddStat, with retail table-version argument and array's 64-bit count.
// 0x0000000140254130
void STATLIST_AddStat(unsigned char version,StatList* p,int stat,int value,unsigned short layer){
 if(!p||!value)return;
 unsigned packed=(stat<<16)+layer;
 auto found=sub_0000000140250C10(&p->stats,packed);
 if(!found)found=((Entry*)sub_0000000140250C90((Table_140250C10*)&p->stats, packed));
 found->value+=value;
 if(!found->value)Remove(&p->stats,found);
 sub_0000000140252730(version,p,packed,value,nullptr);
 if(p->flags<0&&p->ownerType==0)sub_0000000140250DE0(version,p,packed);
}
