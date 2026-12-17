struct Game{char p[0x170];unsigned frame;};
struct Unit{int type;char p[8];int mode;char p2[0x114];unsigned flags,flags2;};
void sub_00000001403AAEE0(Game*,Unit*,int); // 0x00000001403AAEE0
void sub_0000000140336780(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
// Non-original partial gameplay unit view; opaque missing callee is not reconstructed.
// 0x00000001403DB760
void sub_00000001403DB760(Game* game,Unit* unit,unsigned char value){if(!unit)return;if(unit->flags&0x10000)return;if(unit->type!=0){if(unit->type==1){if(unit->mode==0||unit->mode==12)goto done;}else if(unit->flags2&0x4000000)return;}else {if(unit->mode==0||unit->mode==17)goto done;}sub_00000001403AAEE0(game,unit,0);sub_0000000140336780(game,unit,7,game->frame+75,value,0,0);done:;}
