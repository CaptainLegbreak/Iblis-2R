#include "D2Assert.h"
// Complete Unknown004F4590.cpp19, validatedClientDo16.
struct Unit{int type;char gap4[0x66];unsigned char actionFrame;char gap6B[0x152];unsigned char version;};
struct Record_1401B7560{char prefix[0x158];short soundA,soundB;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same real Skills record with actualsound158/15A projection.
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
// 0x1401F7870
int sub_00000001401F7870(Unit*u,int id,int unusedLevel){D2_ASSERT(u);if(u->actionFrame==3){auto row=sub_000000014006CD90(u->version,id);if(!row)return 0;if(u->type==0&&row->soundA>0)sub_000000014010F530(row->soundA,u,nullptr,nullptr,false);if(u->type==1&&row->soundB>0)sub_000000014010F530(row->soundB,u,nullptr,nullptr,false);}return 1;}
