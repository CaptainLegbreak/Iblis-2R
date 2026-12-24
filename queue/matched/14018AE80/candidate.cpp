#include <cstdint>

struct StatList;struct StatRecord;struct Unit_1400EE480;
struct Unit_14020EC20;struct Entry_14020EC20;struct Record_1400DD5D0;struct Record_1401B7560;
Entry_14020EC20*sub_000000014020EC20(Unit_14020EC20*,int); // 0x14020EC20
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x14020BB00
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
// non-original: inferred unit-version/record field views from their observed offsets.
// 0x14018AE80
void sub_000000014018AE80(Unit_14020EC20*u,int id){auto e=sub_000000014020EC20(u,id);if(e){unsigned char v;if(!u)v=0;else v=*((unsigned char*)u+0x1bd);auto r=sub_00000001400DD5D0(v,350);int n=(int)(unsigned long long)r;if(r)n=sub_000000014020BB00((StatList*)e,350<<16,(StatRecord*)r);auto row=((void*)sub_0000000140067390(v, n));if(row){short value=*(short*)((char*)row+0x164);if(value>0){auto p=((void*)sub_000000014011C0A0((Unit_1400EE480*)u, value));if(p)sub_00000001400EE480(p, (Unit_1400EE480*)u, 1);}}}}


