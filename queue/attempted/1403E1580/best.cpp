// Non-original volatile input view retains the observed fifth-argument snapshot before the life/stat calls.
struct D2UnitStrc;
void sub_00000001403D8530(D2UnitStrc*,int); // 0x00000001403D8530
// iblis: differs canonical Unit and this D2UnitStrc are minimal views of the same native unit pointer.
void sub_00000001403E1250(D2UnitStrc*,int); // 0x00000001403E1250
void sub_00000001403E12D0(D2UnitStrc*,int); // 0x00000001403E12D0
void sub_000000014020E5D0(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted setter definition proves unsigned-short layer, matching other native callers.
struct State3DDEF0{char front[32];int a,b,c,d,e,f;};
struct Monster3DDEF0{char p0[0x1A];unsigned short flags;char p1C[0x5C];State3DDEF0 state;};
struct D2UnitStrc{int type;char p4[0xC];Monster3DDEF0* monster;};
inline Monster3DDEF0* GetMonster(D2UnitStrc* unit){if(unit&&unit->type==1)return unit->monster;return 0;}
// Actual Codex005A0180 flag-query source body specialized for bit200.
inline int HasFlag(D2UnitStrc* unit,int nFlag){const unsigned short mask=(unsigned short)nFlag;auto data=(unit&&unit->type==1)?unit->monster:0;if(!data)return 0;return(unsigned short)(data->flags&mask)!=0;}
// Non-original56-byte live monster-state aggregate, with source-observed movement/parameter fields atA4/A8.
// 0x00000001403E1580
void sub_00000001403E1580(D2UnitStrc* unit,int modifier,int life,int speed,int parameter){int capturedParameter=*(volatile int*)&parameter;sub_00000001403D8530(unit,life);if(HasFlag(unit,0x200))sub_000000014020E5D0(unit,74,0,0);sub_00000001403E1250(unit,speed);auto monster=GetMonster(unit);if(monster){auto state=monster->state;state.d=speed;state.e=capturedParameter;monster->state=state;}sub_00000001403E12D0(unit,modifier);}



