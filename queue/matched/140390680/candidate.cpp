#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
struct Unit{int type;char gap4[12];char*playerData;};struct Op{void*game;Unit*object;Unit*player;};struct ShrineRecord;
extern "C" char* Reverse(char*); // 0x00000001414F1E50
// Source ObjMode1595 establishes opaque ordinary CRT string-reverse role; no runtime implementation reconstructed.
inline char* PlayerData(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==0);return u->playerData;}
// non-original: explicit bounded copy model for the modern 60-byte player name limit, including terminator. Source classic shrine used16-byte strncpy; retail uses capped61-byte scan and60-byte payload.
inline unsigned long long BoundedLength(const char*source,unsigned long long limit){const char*end=source+limit;const char*p=source;while(p<end&&*p)++p;return p-source;}
inline const unsigned long long& Minimum(const unsigned long long&a,const unsigned long long&b){return b<a?b:a;}
inline void CopyName(char*dest,const char*source){unsigned long long maximum=60;auto count=BoundedLength(source,61);unsigned long long length=Minimum(maximum,count);memcpy(dest,source,length);dest[length]=0;}
// 0x140390680
void D2GAME_SHRINES_Enirhs(unsigned char dataset,Op*op,ShrineRecord*record){char*name=PlayerData(op->player);if(name)CopyName(name,Reverse(name));}

