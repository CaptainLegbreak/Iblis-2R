#include "D2Assert.h"
#include <string.h>
struct Record_1401B7560{char aData[0x2ec];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Unit_14027D6D0;
void*sub_000000014027D6D0(Unit_14027D6D0*); // 0x14027D6D0
struct Inventory{unsigned signature;char gap4[0x3c];void*cursor;};struct Skill{Record_1401B7560*record;};struct Skills{char prefix[0x18];Skill*current;};
struct Unit{unsigned type;int classId;unsigned id,mode;char gap10[0x3c];int value4c;char gap50[0xb0];Skills*skills;char gap108[0xb5];unsigned char version;};
template<class T>inline T Read(const char*p){T v;memcpy(&v,p,sizeof v);return v;}
inline int Mode18(Unit*u,Skills*skills){if(!skills||!skills->current)return 1;auto r=skills->current->record;if(!r)return 0;if((unsigned char)r->aData[0x30]!=0x12)return 1;if(!((unsigned char)r->aData[0x27]&0x80))return 0;unsigned char threshold=r->aData[0x36];if(!threshold||threshold==255)return 0;return (u->value4c>>8)>=threshold;}
// 0x140075F80
int sub_0000000140075F80(Unit*u){D2_ASSERT(u);auto inventory=static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(u)));if(inventory&&inventory->signature==0x1020304&&inventory->cursor)return 0;if(u->type!=0)return 0;auto skills=u->skills;if(skills&&skills->current&&skills->current->record){auto r=skills->current->record;if((unsigned char)r->aData[0x24]&0x10){auto p=sub_000000014006CD90(u->version,Read<short>(r->aData));return p&&Read<int>(p->aData+0x1d4)==2;}}switch(u->mode){case 0:case 4:case 7:case 8:case 9:case 10:case 11:case 12:case 17:case 19:return 0;case 13:if(u->classId==3||u->classId==5)return 0;break;case 14:if(u->classId==6)return 0;break;case 15:case 16:if(u->classId>=4&&u->classId<=6)return 0;break;case 18:return Mode18(u,skills);}return 1;}
