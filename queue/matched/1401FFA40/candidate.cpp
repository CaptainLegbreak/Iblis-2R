#include "D2Assert.h"
// Complete primary Unknown004F1430.cpp145 AuraStateOverlay; modern GFX overlay API has seven inputs, established from full ordinary callee1349B audit.
struct Unit{char prefix[0x1BD];unsigned char version;};
struct Record_1401B7560{char prefix[0xA0];short state;char gapA2[0xC4];short overlayA,overlayB;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct D2UnitStrc;
unsigned sub_000000014029D380(D2UnitStrc*,int); // 0x14029D380
void sub_00000001400E2380(Unit*,int,int,int,int,int,int); // 0x1400E2380
// iblis: differs Full current ordinary GFX0E2380 body has prologue delta148, only incoming stack5/6/7 at170/178/180; no188/eighth read or escape. Classic USED speed-jitter branch is removed entirely: current publishes recordC4<<4 directly. This is labelled modern API adaptation, not an unused argument/clobber invention.
struct Tables{char prefix[0x2D0];int states;char gap2D4[0xF94];int overlays;};struct D2DataTablesSlotStrc{Tables*t;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs same actual16B slot prefix, counts2D0/1268.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].t;}
// 0x1401FFA40
int sub_00000001401FFA40(Unit*u,int id,int unusedLevel){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;if(row->state<0||row->state>=GetTables(version)->states)return 0;if(row->overlayA<0||row->overlayA>=GetTables(version)->overlays)return 0;int overlay=row->overlayA;if(row->overlayB>=0&&row->overlayB<GetTables(version)->overlays&&sub_000000014029D380(reinterpret_cast<D2UnitStrc*>(u),row->state))overlay=row->overlayB;sub_00000001400E2380(u,overlay,2,0,0,0,0);return 1;}

