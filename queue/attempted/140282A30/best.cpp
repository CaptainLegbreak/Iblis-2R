// Non-original partial mode-mapping unit prefix, with explicit signed class-index view.
struct Unit{unsigned type,classId;int id,mode;char pad[0x1ad];unsigned char version;};struct Unit_1402844D0;
void sub_0000000140293F90(Unit*,unsigned*,unsigned*,int*); // 0x0000000140293F90
bool sub_00000001402844D0(Unit_1402844D0*); // 0x00000001402844D0
Unit* sub_00000001402826C0(Unit*); // 0x00000001402826C0
unsigned short sub_0000000140273EC0(unsigned char,unsigned); // 0x0000000140273EC0
extern int g_0000000141728950[][8]; // 0x0000000141728950
// Non-original volatile output captures retain separate retail initialization stores.
// 0x0000000140282A30
int sub_0000000140282A30(Unit* unit){volatile unsigned type,index;int mode;if(!unit){type=6;index=-1;mode=0;}else{type=unit->type;index=unit->classId;mode=unit->mode;}sub_0000000140293F90(unit,(unsigned*)&type,(unsigned*)&index,&mode);if(type!=0)return 0;switch(mode){case 7:case 8:break;case 15:case 16:if(!sub_00000001402844D0((Unit_1402844D0*)unit))return 0;break;default:return 0;}unsigned short weapon=0;auto item=sub_00000001402826C0(unit);if(item)weapon=sub_0000000140273EC0(item->version,item->classId);return g_0000000141728950[weapon][(int)index];}
