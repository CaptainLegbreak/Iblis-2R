struct SkillRecord{unsigned short id;char gap2[0x22];unsigned char flags;};struct Skill{SkillRecord*record;Skill*next;char gap10[0x20];int townMode;char gap34[0x10];int owner;};struct Skills{Skill*first;char gap8[0x10];Skill*used;};
struct Unit{unsigned type;int classId,id;unsigned mode;char gap10[0xf0];Skills*skills;char gap108[0x1c];unsigned flags;char gap128[0x95];unsigned char version;};
struct ObjectRecord{char gap[0x85];unsigned char selectable[8];char gap8D[0x53];unsigned char collision[8];char tail[0x80];};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
void sub_0000000140262540(Unit*); // 0x0000000140262540
// iblis: differs same actual Unit identity and refresh entry, consumed prefix only.
ObjectRecord*sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs same actual168-byte objectrecord columns selectable85/collisionE0.
void sub_0000000140237A30(Unit*); // 0x0000000140237A30
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same actual opaque Unit/Room identities, consumed prefixes only.
int sub_000000014023D330(Unit*); // 0x000000014023D330
// Positive sourceCanDualWield3516 and mediumcalleeorder6235A0; matched2844D0 caller corroborates ordinary capability role.
void sub_000000014020EA50(Unit*); // 0x000000014020EA50
void sub_0000000140238090(Unit*); // 0x0000000140238090
// Actual source Units3834 StartAnimFrame, kept opaque, no helperbody/clobber claims.
// Modern player replay-mode classifier; exact current mode4/9/13(flags10)/19 source delta, no original helper identity claimed.
inline int Replay(Unit*u,unsigned mode){switch(mode){case 4:case 9:case 19:return true;case 13:{auto s=u->skills;if(!s)return false;auto used=s->used;if(!used||!used->record)return false;return(used->record->flags&0x10)!=0;}default:return false;}}
inline int Town(Unit*u){auto room=UNITS_GetRoom(u);if(!room)return true;switch(room->ex->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
inline Skill*Attack(Unit*u){if(!u->skills)return nullptr;for(auto s=u->skills->first;s;s=s->next)if(s->record->id==0&&s->owner==-1)return s;return nullptr;}
// Complete primary Units2817 ChangeAnimMode with positively corroborated modern replay/objectselection/town-dualwield source deltas. All outgoing helpers ordinary/source-known, no downstream body inspection.
// 0x0000000140238380
int UNITS_ChangeAnimMode(Unit*u,int mode){if(!u||u->type==5)return 0;if(u->mode==(unsigned)mode&&(u->type!=0||!Replay(u,u->mode)||mode==19)){if(!(u->type==1&&u->mode==1)){sub_0000000140262540(u);u->flags|=1;}return 0;}unsigned char version=u->version;sub_0000000140262540(u);u->flags|=1;u->mode=mode;if(u->type==2){auto r=sub_0000000140254330(version,u->classId);if(!r->collision[u->mode])sub_0000000140237A30(u);unsigned flags=u->flags;if(r->selectable[u->mode])flags|=2;else flags&=~2u;u->flags=flags;}else if(u->type==0&&mode==5&&Town(u)&&sub_000000014023D330(u)){if(auto skill=Attack(u))skill->townMode=5;}sub_000000014020EA50(u);sub_0000000140238090(u);return 1;}


