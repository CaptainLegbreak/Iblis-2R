#include <cstring>
struct Entry_14020B870 {unsigned packed;int value;};typedef Entry_14020B870 Stat;typedef Entry_14020B870 Entry;
struct Table_14020B870 {Entry* data;unsigned long long size;};typedef Table_14020B870 StatArray;typedef Table_14020B870 Array;
struct StatList {char pad00[8];int ownerType;char pad0C[0x10];int flags;char pad20[0x10];StatArray stats;};typedef StatList List;
Entry_14020B870* sub_000000014020B870(Table_14020B870*,int); // 0x000000014020B870
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array,int key);   // 0x000000014020B8F0
void sub_000000014020D0C0(unsigned char,StatList*,unsigned,int,void*); // 0x000000014020D0C0
void sub_000000014020BA40(unsigned char,List*,unsigned); // 0x000000014020BA40
inline void ShiftStats(Stat* first,Stat* last,Stat* destination){memcpy(destination,first,(last-first)*sizeof(Stat));}
inline void Remove(StatArray* a,Stat* p){auto index=p-a->data;auto at=a->data+index;ShiftStats(at+1,a->data+a->size,at);--a->size;}
// STATLIST_SetBaseStat-like retail setter, sharing verified range-erasure helpers.
// 0x000000014020E3E0
int STATLIST_SetStatValue(unsigned char version,StatList* p,int stat,int value,unsigned short layer){if(!p)return 0;unsigned packed=(stat<<16)+layer;auto found=sub_000000014020B870(&p->stats,packed);if(!found){if(!value)return 0;found=((Entry*)sub_000000014020B8F0((Table_14020B870*)&p->stats, packed));}int delta=value-found->value;if(!delta)return 0;if(!value)Remove(&p->stats,found);else found->value=value;sub_000000014020D0C0(version,p,packed,delta,nullptr);if(p->flags<0&&p->ownerType==0)sub_000000014020BA40(version,p,packed);return 1;}
