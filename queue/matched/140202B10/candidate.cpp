struct D2UnitStrc{char prefix[0x1BD];unsigned char tableIndex;};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs actual verified Record_1401B7560* result versus legacyvoid*, same physical version/id arguments.
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
void sub_00000001402028C0(D2UnitStrc*,int,int,int,int,int,int,int); // 0x00000001402028C0
inline unsigned char Version(D2UnitStrc* unit){if(unit)return unit->tableIndex;return 0;}
// 0x0000000140202B10
int sub_0000000140202B10(D2UnitStrc* unit,int id,int extra){if(!sub_000000014006CD90(Version(unit),id))return 0;int score=sub_0000000140200DF0(unit,id);if(score<0)return 0;int x,y;if(!sub_00000001401B7730(unit,&x,&y))return 0;int value=sub_0000000140200F70(unit,id,extra);if(!value)return 0;sub_00000001402028C0(unit,x,x,y,id,extra,score,value);return 1;}
