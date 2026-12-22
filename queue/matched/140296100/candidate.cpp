struct Object_1402019A0;
struct Record_1401B7560 {char pad[0x24];unsigned flags;char pad28[0x30];int formula;char tail[0x2ec-0x5c];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
inline int Index(int value,int count){if(value<1)return 1;return value>count?count:value;}
// 0x0000000140296100
int sub_0000000140296100(unsigned char version,Object_1402019A0* unit,int skill,int level,const short* values,int count){if(!values||count<=0)return -1;auto record=sub_000000014006CD90(version,skill);if(!record)return -1;if((record->flags&4)&&record->formula!=-1){long long index=sub_00000001402C1610(version,unit,record->formula,skill,level);index=Index(index,count);short value=values[index-1];if(value>=0)return value;}return values[0];}
