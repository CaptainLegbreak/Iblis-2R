struct Game;struct Unit_1402CAF80;
int sub_00000001403B4750(Game*,Unit_1402CAF80*,int*,int*); // 0x00000001403B4750
// iblis: differs caller tests EAX; existing void declaration discards this status.
int sub_00000001404495E0(Unit_1402CAF80*,int); // 0x00000001404495E0
Unit_1402CAF80* sub_00000001403AF9F0(Game*,Unit_1402CAF80*,int,int,int,int,int,int); // 0x00000001403AF9F0
inline int GetId_14044A940(Unit_1402CAF80*u){unsigned id=~0u;if(u)id=*reinterpret_cast<unsigned*>(reinterpret_cast<char*>(u)+0x12c);return id;}
// 0x000000014044A940
int sub_000000014044A940(Game*g,Unit_1402CAF80*u,int skill,int level){int x,y;if(sub_00000001403B4750(g,u,&x,&y)&&level>0){int missile=sub_00000001404495E0(u,skill);if(missile>0){sub_00000001403AF9F0(g,u,skill,level,GetId_14044A940(u),missile,x,y);return 1;}}return 0;}
