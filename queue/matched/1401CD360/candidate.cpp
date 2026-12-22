#include <cstdint>

struct StatList;struct StatRecord;struct Unit_14010D840;
struct Unit_140254A60;struct Entry_140254A60;struct Record_1400F94C0;struct Record_1401B7560;
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x140254A60
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
struct Item_1401414C0;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
// non-original: inferred unit-version/record field views from their observed offsets.
// 0x1401CD360
void sub_00000001401CD360(Unit_140254A60*u,int id){auto e=sub_0000000140254A60(u,id);if(e){unsigned char v;if(!u)v=0;else v=*((unsigned char*)u+0x1bd);auto r=sub_00000001400F94C0(v,350);int n=(int)(unsigned long long)r;if(r)n=sub_0000000140250EA0((StatList*)e,350<<16,(StatRecord*)r);auto row=((void*)sub_000000014006CD90(v, n));if(row){short value=*(short*)((char*)row+0x164);if(value>0){auto p=((void*)sub_00000001401414C0((Unit_14010D840*)u, value));if(p)sub_000000014010D840(p, (Unit_14010D840*)u, 1);}}}}


