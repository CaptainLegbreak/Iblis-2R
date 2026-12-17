struct Unit;struct Unit_14027D6D0;void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
Unit* sub_000000014006DD30(int,int); // 0x000000014006DD30
struct Record_14025BCE0{char pad[0x11e];unsigned char width,height;};Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
struct Unit{int type;unsigned id;char pad[0x1bd-8];unsigned char version;};struct Data{unsigned magic;char pad[0x3c];Unit*target;};struct Size{int width,height;};extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern int g_mode; // 0x0000000141EDB0CC
extern int g_id; // 0x0000000141EDB0D4
// 0x0000000140223650
// Labelled volatile full-word input view retains the observed incoming-word home and two low-byte reloads.
// Labelled explicit output view models the observed hidden RDX result buffer for this eight-byte value.
Size* sub_0000000140223650(volatile unsigned long long fallback,Size*out){int width=1,height=1;auto player=sub_0000000140073B10(g_PlayerIndex);if(player){auto data=static_cast<Data*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(player)));Unit*unit;if(!data)unit=nullptr;else if(data->magic!=0x01020304)unit=nullptr;else unit=data->target;if(unit&&!(g_mode==2&&sub_000000014006DD30(g_id,4))){auto record=unit->type==4?sub_000000014025BCE0(unit->version,unit->id):nullptr;if(record){width=record->width;height=record->height;}else {width=static_cast<unsigned char>(fallback);height=static_cast<unsigned char>(fallback);}}}out->width=width;out->height=height;return out;}
