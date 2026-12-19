#include "D2Assert.h"
#include <string.h>
using U64=unsigned long long;
struct Record_14006CAE0{char aData[0x1fc];};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
struct D2DataTablesStrc{char prefix[0xf90];Record_14006CAE0*pRecords_1368;U64 nRecords_1368;};struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
extern const int g_0000000141635EF0[4]; // 0x141635EF0
struct Unit{unsigned type;int id;char gap8[0x11c];unsigned flags;char gap128[0x95];unsigned char version;};
inline int Base(Unit*u){int id=u->id;auto r=sub_000000014006CAE0(u->version,id);if(r)id=*reinterpret_cast<short*>(r->aData+0x32);return id;}
inline bool Wraith(unsigned char v,int id){if(id<0)return false;D2_ASSERT(v>=1&&v<=3);int count;memcpy(&count,&g_aDataTables[v].pDataTables->nRecords_1368,4);return id<count&&(short)id==38;}
inline unsigned Flag(Record_14006CAE0*r,unsigned mask){unsigned value=(unsigned char)r->aData[0x3d];return value&mask;}
inline int CanTown(Unit*u){if(u->type!=1)return false;auto r=sub_000000014006CAE0(u->version,u->id);if(!r)return false;if(Flag(r,1))return 1;if(Flag(r,4))return 1;return (int)(u->flags>>31);}
inline unsigned Interact(Unit*u){auto r=sub_000000014006CAE0(u->version,u->id);if(r)return Flag(r,2);return 0;}
// Source D2MOO Path.cpp674 CollisionPatternFromSize, D2R Wraith override and versioned tables.
// 0x14026B8F0
int sub_000000014026B8F0(Unit*u,int size){if((unsigned)size<=3){int pattern=g_0000000141635EF0[size];if(u&&u->type==1){int id=Base(u);if(Wraith(u->version,id))pattern=5;else if(CanTown(u)){if(!Interact(u)){switch(pattern){case 1:pattern=3;break;case 2:pattern=4;break;}}}}return pattern;}return 1;}

