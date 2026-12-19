#include <cstring>
struct Stat {unsigned packed;int value;};
struct StatArray {Stat* data;unsigned long long size;};
struct StatList {char pad00[8];int ownerType;char pad0C[0x10];int flags;char pad20[0x10];StatArray stats;};
Stat* sub_0000000140250C10(StatArray*,unsigned); // 0x0000000140250C10
Stat* sub_0000000140250C90(StatArray*,unsigned); // 0x0000000140250C90
void sub_0000000140252730(unsigned char,StatList*,unsigned,int,void*); // 0x0000000140252730
void sub_0000000140250DE0(unsigned char,StatList*,int); // 0x0000000140250DE0
inline void ShiftStats(Stat* first,Stat* last,Stat* destination){memcpy(destination,first,(last-first)*sizeof(Stat));}
inline void Remove(StatArray* a,Stat* p){auto index=p-a->data;auto at=a->data+index;ShiftStats(at+1,a->data+a->size,at);--a->size;}
// STATLIST_SetBaseStat-like retail setter, sharing verified range-erasure helpers.
// 0x0000000140254220
int sub_0000000140254220(unsigned char version,StatList* p,int stat,int value,unsigned short layer){if(!p)return 0;unsigned packed=(stat<<16)+layer;auto found=sub_0000000140250C10(&p->stats,packed);if(!found){if(!value)return 0;found=sub_0000000140250C90(&p->stats,packed);}int delta=value-found->value;if(!delta)return 0;if(!value)Remove(&p->stats,found);else found->value=value;sub_0000000140252730(version,p,packed,delta,nullptr);if(p->flags<0&&p->ownerType==0)sub_0000000140250DE0(version,p,packed);return 1;}
