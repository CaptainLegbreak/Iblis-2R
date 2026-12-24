struct Object_1401B5340;
struct Record_1401B7560 {char pad[0x24];unsigned flags;char pad28[0x30];int formula;char tail[0x2ec-0x5c];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
inline int Index(int value,int count){if(value<1)return 1;return value>count?count:value;}
// 0x000000014024F140
int sub_000000014024F140(unsigned char version,Object_1401B5340* unit,int skill,int level,const short* values,int count){if(!values||count<=0)return -1;auto record=sub_0000000140067390(version,skill);if(!record)return -1;if((record->flags&4)&&record->formula!=-1){long long index=sub_000000014028D240(version,unit,record->formula,skill,level);index=Index(index,count);short value=values[index-1];if(value>=0)return value;}return values[0];}
