struct StatList;struct StatRecord;struct Unit_0000000140130B20;
struct Unit_140254A60;struct Entry_140254A60;struct Record_1400F94C0;struct Record_1401B7560;
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x140254A60
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
void*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
// non-original: inferred unit-version/record field views from their observed offsets.
// 0x1401CD360
void sub_00000001401CD360(Unit_140254A60*u,int id){auto e=sub_0000000140254A60(u,id);if(e){unsigned char v;if(!u)v=0;else v=*((unsigned char*)u+0x1bd);auto r=sub_00000001400F94C0(v,350);int n=(int)(unsigned long long)r;if(r)n=sub_0000000140250EA0((StatList*)e,350<<16,(StatRecord*)r);auto row=sub_000000014006CD90(v,n);if(row){short value=*(short*)((char*)row+0x164);if(value>0){auto p=sub_00000001401414C0((Unit_0000000140130B20*)u,value);if(p)sub_000000014010D840(p,(Unit_0000000140130B20*)u,1);}}}}


