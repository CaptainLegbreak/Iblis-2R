// Non-original minimal unit stats/bitwriter view; actual full64-bit R8 bit-count is proved by7CD3B0 complete guarded body.
struct StatList;struct Unit{char p[0x88];StatList* stats;char p90[0x58];int fieldE8;char pEC[0x3c];unsigned flagsEx;char p12c[0x91];unsigned char version;};struct Record_1400F94C0{char p[0x144];};struct StatRecord;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_00000001407CD3B0(void*,unsigned,unsigned long long); // 0x00000001407CD3B0
// iblis: differs actualcallee MOVR10,R8 thenfull64bit count arithmetic; prior int declarations underspecify thisABI.
__forceinline int Quantity(Unit* unit){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto rec=sub_00000001400F94C0(unit->version,14);if(!rec)return 0;return sub_0000000140250F10(list,14<<16,(StatRecord*)rec);}
__forceinline unsigned Clamp(unsigned value,unsigned maximum){auto low=value>0?value:0;return low<maximum?low:maximum;}
__forceinline void Write(void* writer,unsigned value,unsigned long long width){if(width<32)value=Clamp(value,(1U<<width)-1);sub_00000001407CD3B0(writer,value,width);}
// 0x0000000140279AC0
void sub_0000000140279AC0(Unit* unit,void* writer){int quantity=Quantity(unit);Write(writer,quantity>=4096?1:0,1);Write(writer,quantity,quantity>=4096?32:12);unsigned flag=0;if(unit&&(unit->flagsEx&0x400)&&!unit->fieldE8)flag=1;sub_00000001407CD3B0(writer,flag,1);}


