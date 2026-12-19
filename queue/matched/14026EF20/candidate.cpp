struct Record_14025BCE0{char unknown[0x80];unsigned code,base,exceptional,elite;char gap90[0x9E];short type;char gap130[0xA];unsigned char flag;char tail[0x85];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
int sub_00000001402737B0(unsigned char,unsigned,int); // 0x00000001402737B0
// Inferred item-table eligibility predicate; canonical record1C0 layout retained, category numbers follow observed calls.
// 0x000000014026EF20
int sub_000000014026EF20(unsigned char version,unsigned index){auto record=sub_000000014025BCE0(version,index);if(!sub_00000001402737B0(version,index,50)&&!sub_00000001402737B0(version,index,45))return 0;auto code=record->code;if(record->exceptional!=code&&record->elite!=code)return 0;auto again=sub_000000014025BCE0(version,index);if(again&&again->type==38)return 0;if(record->flag)return 0;return 1;}
