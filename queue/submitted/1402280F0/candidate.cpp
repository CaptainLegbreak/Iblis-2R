#include "D2Assert.h"
struct Record_140214DE0{char unknown[0x80];unsigned code,base,exceptional,elite;char gap90[0x9E];short type;char gap130[0xA];unsigned char flag;char tail[0x85];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
int sub_000000014022CB10(unsigned char,unsigned,int); // 0x000000014022CB10
// iblis: differs the same parameters, under the types this unit uses
// Inferred item-table eligibility predicate; canonical record1C0 layout retained, category numbers follow observed calls.
// 0x00000001402280F0
int sub_00000001402280F0(unsigned char version,unsigned index){auto record=sub_0000000140214DE0(version,index);if(!sub_000000014022CB10(version,index,50)&&!sub_000000014022CB10(version,index,45))return 0;auto code=record->code;if(record->exceptional!=code&&record->elite!=code)return 0;auto again=sub_0000000140214DE0(version,index);D2_ASSERT(again); if(again->type==38)return 0;if(record->flag)return 0;return 1;}
