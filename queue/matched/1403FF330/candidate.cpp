struct D2GameStrc;struct D2UnitStrc;struct Game;struct Unit_140281A90;
int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x0000000140368A20
int sub_00000001403FDFD0(D2UnitStrc*,int); // 0x00000001403FDFD0
Unit_140281A90* sub_0000000140363CE0(Game*,Unit_140281A90*,int,int,int,int,int,int); // 0x0000000140363CE0
inline int GetId_1403FF330(D2UnitStrc*u){unsigned id=~0u;if(!u)return id;id=*reinterpret_cast<unsigned*>(reinterpret_cast<char*>(u)+0x12c);return id;}
// 0x00000001403FF330
int sub_00000001403FF330(D2GameStrc*g,D2UnitStrc*u,int skill,int level){int x,y;if(sub_0000000140368A20(g,u,&x,&y)&&level>0){int missile=sub_00000001403FDFD0(u,skill);if(missile>0){sub_0000000140363CE0((Game*)g,(Unit_140281A90*)u,skill,level,GetId_1403FF330(u),missile,x,y);return 1;}}return 0;}
