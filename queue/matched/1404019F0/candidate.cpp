struct Game{char unknown[0x106];unsigned char version;};
struct Unit_140281A90{char unknown[0x124];unsigned int flags;};
void* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_0000000140368A20(Game*,Unit_140281A90*,int*,int*); // 0x0000000140368A20
// iblis: differs native tests EAX success after this two-output coordinate helper; some earlier callers ignore its result.
void* sub_0000000140401410(Game*,Unit_140281A90*,int,int,void*,int,int); // 0x0000000140401410
// non-original: inferred game version record lookup and coordinate-driven skill action creation.
// 0x00000001404019F0
int sub_00000001404019F0(Game* game,Unit_140281A90* unit,int skill,int level){
 auto record=sub_0000000140067390(game->version,skill);
 if(record){if(unit)unit->flags|=0x40;int x,y;if(sub_0000000140368A20(game,unit,&x,&y)){if(sub_0000000140401410(game,unit,x,y,record,skill,level))return 1;}}
 return 0;
}
