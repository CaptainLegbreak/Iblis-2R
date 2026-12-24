#include "D2Assert.h"
// Complete Unknown004F4590.cpp19, validatedClientDo16.
struct Unit{int type;char gap4[0x66];unsigned char actionFrame;char gap6B[0x152];unsigned char version;};
struct Record_1401B7560{char prefix[0x158];short soundA,soundB;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same real Skills record with actualsound158/15A projection.
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
// 0x1401B6E40
int sub_00000001401B6E40(Unit*u,int id,int unusedLevel){D2_ASSERT(u);if(u->actionFrame==3){auto row=sub_0000000140067390(u->version,id);if(!row)return 0;if(u->type==0&&row->soundA>0)sub_00000001400F0180(row->soundA,u,nullptr,nullptr,false);if(u->type==1&&row->soundB>0)sub_00000001400F0180(row->soundB,u,nullptr,nullptr,false);}return 1;}
