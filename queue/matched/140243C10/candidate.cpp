#include <algorithm>
struct Unit {int type;int classId;};
struct Record_140214DE0 {char pad0[0x143];unsigned char flag143;char pad144[0x24];unsigned char normal[0x22];unsigned char alternate[0x2a];unsigned char flag1B4;};
struct Record_1400670E0 {char pad[0x3d];unsigned char flags;};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
int GetItemCode(Unit*); // 0x00000001402275A0
struct Row {short id;char pad[0x16];int slot;};
extern Row g_00000001418FFAE0[43]; // 0x00000001418FFAE0
extern int g_0000000141C3A2B0[4]; // 0x0000000141C3A2B0
inline int ClassId(Unit* item) {if(!item)return -1;return item->classId;}
inline bool Special(Unit* item) {auto code=GetItemCode(item);auto end=g_0000000141C3A2B0+4;return std::find(g_0000000141C3A2B0,end,code)!=end;}
// 0x0000000140243C10
unsigned char sub_0000000140243C10(unsigned char version,bool checkSpecial,int body,Unit* item) {
 if(checkSpecial && Special(item))return true;
 auto record=sub_0000000140214DE0(version,ClassId(item));if(!record)return false;
 auto bodyRecord=sub_00000001400670E0(version,body);if(!bodyRecord || !(bodyRecord->flags&2))return false;
 Row* found=nullptr;
 for(int i=0;i<43 && !found;++i)if(g_00000001418FFAE0[i].id==body)found=&g_00000001418FFAE0[i];
 if(!found || found->slot<0 || !record->flag143)return false;
 if(!record->normal[found->slot] && !record->alternate[found->slot])return false;
 if(!record->flag1B4)return false;
 return true;
}
