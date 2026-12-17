struct D2GameStrc{char pad[0x106];unsigned char version;};struct D2UnitStrc;struct StatList;struct StatRecord;struct Record_1400F94C0{char aData[0x144];};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x0000000140250EA0
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actual submitted3772D0 definition returns D2UnitStrc*, prior void declarations discardreturn.
// Non-original out-result wrapper expresses the same versioned lookup and full stat value, without changing either real callee.
template<class T>inline void Get(unsigned char version,StatList* list,int stat,T& value){auto record=sub_00000001400F94C0(version,stat);if(!record){value=0;return;}value=sub_0000000140250EA0(list,stat<<16,(StatRecord*)record);}
// 0x00000001403B7670
D2UnitStrc* sub_00000001403B7670(D2GameStrc* game,StatList* list){unsigned char version=game->version;if(!list)return nullptr;unsigned id;Get(version,list,354,id);int type;Get(version,list,353,type);if(id>=1u&&id<=0xfffffffeu&&type==3)return sub_00000001403772D0(game,type,id);return nullptr;}
