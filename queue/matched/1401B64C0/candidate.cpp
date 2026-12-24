struct D2UnitStrc{char prefix[0x1BD];unsigned char tableIndex;};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs actual verified Record_1401B7560* result versus legacyvoid*, same physical version/id arguments.
int sub_00000001401B4790(D2UnitStrc*,int); // 0x00000001401B4790
int sub_0000000140180A70(D2UnitStrc*,int*,int*); // 0x0000000140180A70
int sub_00000001401B4910(D2UnitStrc*,int,int); // 0x00000001401B4910
void sub_00000001401B6270(D2UnitStrc*,int,int,int,int,int,int,int); // 0x00000001401B6270
inline unsigned char Version(D2UnitStrc* unit){if(unit)return unit->tableIndex;return 0;}
// 0x00000001401B64C0
int sub_00000001401B64C0(D2UnitStrc* unit,int id,int extra){if(!sub_0000000140067390(Version(unit),id))return 0;int score=sub_00000001401B4790(unit,id);if(score<0)return 0;int x,y;if(!sub_0000000140180A70(unit,&x,&y))return 0;int value=sub_00000001401B4910(unit,id,extra);if(!value)return 0;sub_00000001401B6270(unit,x,x,y,id,extra,score,value);return 1;}
