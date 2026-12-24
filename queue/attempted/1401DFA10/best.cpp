struct Unit;struct Unit_140236970;void* sub_0000000140236970(Unit_140236970*); // 0x0000000140236970
Unit* sub_000000014006B290(int); // 0x000000014006B290
Unit* sub_0000000140067470(int,int); // 0x0000000140067470
struct Record_140214DE0{char pad[0x11e];unsigned char width,height;};Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
struct Unit{int type;unsigned id;char pad[0x1bd-8];unsigned char version;};struct Data{unsigned magic;char pad[0x3c];Unit*target;};struct Size{int width,height;};extern int g_PlayerIndex; // 0x0000000141DD2314
extern int g_mode; // 0x0000000141DEBE64
extern int g_id; // 0x0000000141DEBE6C
// 0x00000001401DFA10
// Labelled volatile full-word input view retains the observed incoming-word home and two low-byte reloads.
// Labelled explicit output view models the observed hidden RDX result buffer for this eight-byte value.
Size* sub_00000001401DFA10(volatile unsigned long long fallback,Size*out){int width=1,height=1;auto player=sub_000000014006B290(g_PlayerIndex);if(player){auto data=static_cast<Data*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(player)));Unit*unit;if(!data)unit=nullptr;else if(data->magic!=0x01020304)unit=nullptr;else unit=data->target;if(unit&&!(g_mode==2&&sub_0000000140067470(g_id,4))){auto record=unit->type==4?sub_0000000140214DE0(unit->version,unit->id):nullptr;if(record){width=record->width;height=record->height;}else {width=static_cast<unsigned char>(fallback);height=static_cast<unsigned char>(fallback);}}}out->width=width;out->height=height;return out;}
