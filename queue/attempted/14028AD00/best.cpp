#include <algorithm>
struct Unit {int type;int classId;};
struct Record_14025BCE0 {char pad0[0x143];unsigned char flag143;char pad144[0x24];unsigned char normal[0x22];unsigned char alternate[0x2a];unsigned char flag1B4;};
struct Record_14006CAE0 {char pad[0x3d];unsigned char flags;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
int GetItemCode(Unit*); // 0x000000014026E470
struct Row {short id;char pad[0x16];int slot;};
extern Row g_00000001419EEB50[43]; // 0x00000001419EEB50
extern int g_0000000141D294C0[4]; // 0x0000000141D294C0
inline int ClassId(Unit* item) {if(!item)return -1;return item->classId;}
inline bool Special(Unit* item) {auto code=GetItemCode(item);auto end=g_0000000141D294C0+4;return std::find(g_0000000141D294C0,end,code)!=end;}
// 0x000000014028AD00
unsigned char sub_000000014028AD00(unsigned char version,bool checkSpecial,int body,Unit* item) {
 if(checkSpecial && Special(item))return true;
 auto record=sub_000000014025BCE0(version,ClassId(item));if(!record)return false;
 auto bodyRecord=sub_000000014006CAE0(version,body);if(!bodyRecord || !(bodyRecord->flags&2))return false;
 Row* found=nullptr;
 for(int i=0;i<43 && !found;++i)if(g_00000001419EEB50[i].id==body)found=&g_00000001419EEB50[i];
 if(!found || found->slot<0 || !record->flag143)return false;
 if(!record->normal[found->slot] && !record->alternate[found->slot])return false;
 if(!record->flag1B4)return false;
 return true;
}
