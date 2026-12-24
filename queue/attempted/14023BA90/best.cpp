// Non-original partial mode-mapping unit prefix, with explicit signed class-index view.
struct Unit{unsigned type,classId;int id,mode;char pad[0x1ad];unsigned char version;};struct Unit_14023D4E0;
void sub_000000014024CFD0(Unit*,unsigned*,unsigned*,int*); // 0x000000014024CFD0
bool sub_000000014023D4E0(Unit_14023D4E0*); // 0x000000014023D4E0
Unit* sub_000000014023B720(Unit*); // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x000000014022D2B0
extern int g_000000014163C5D0[][8]; // 0x000000014163C5D0
// Non-original volatile output captures retain separate retail initialization stores.
// 0x000000014023BA90
int sub_000000014023BA90(Unit* unit){volatile unsigned type,index;int mode;if(!unit){type=6;index=-1;mode=0;}else{type=unit->type;index=unit->classId;mode=unit->mode;}sub_000000014024CFD0(unit,(unsigned*)&type,(unsigned*)&index,&mode);if(type!=0)return 0;switch(mode){case 7:case 8:break;case 15:case 16:if(!sub_000000014023D4E0((Unit_14023D4E0*)unit))return 0;break;default:return 0;}unsigned short weapon=0;auto item=sub_000000014023B720(unit);if(item)weapon=sub_000000014022D2B0(item->version,item->classId);return g_000000014163C5D0[weapon][(int)index];}
