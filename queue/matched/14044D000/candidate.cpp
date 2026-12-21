struct Game{char unknown[0x106];unsigned char version;};
struct Unit_1402CAF80{char unknown[0x124];unsigned int flags;};
void* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_00000001403B4750(Game*,Unit_1402CAF80*,int*,int*); // 0x00000001403B4750
// iblis: differs native tests EAX success after this two-output coordinate helper; some earlier callers ignore its result.
void* sub_000000014044CA20(Game*,Unit_1402CAF80*,int,int,void*,int,int); // 0x000000014044CA20
// non-original: inferred game version record lookup and coordinate-driven skill action creation.
// 0x000000014044D000
int sub_000000014044D000(Game* game,Unit_1402CAF80* unit,int skill,int level){
 auto record=sub_000000014006CD90(game->version,skill);
 if(record){if(unit)unit->flags|=0x40;int x,y;if(sub_00000001403B4750(game,unit,&x,&y)){if(sub_000000014044CA20(game,unit,x,y,record,skill,level))return 1;}}
 return 0;
}
