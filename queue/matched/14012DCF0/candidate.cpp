extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{unsigned low,high;};struct Data{char gap[0xC];short skill,level;};
struct D2UnitStrc{int dwUnitType,classId,id,mode;Data*data;char gap18[0x10];Seed seed;char gap30[0xFC];int castId;};
// Actual supplied152B descriptor3defaultmemberinitializers proven1404587A0, and this targetindependently writes78/8C/90 BEFOREnullableguards. Natural alignment only.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9=0;char payload7C[0x10];bool unknown8C=false;int unknown90=0;};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct D2ActiveRoomStrc;
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct Room_1402AB0A0;
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x1402AB0A0
inline unsigned long long Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
inline int Skill(D2UnitStrc*u){if(u&&u->dwUnitType==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->dwUnitType==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Full primaryMissile1877 old4D2990. Modern4order(owner,parent,x,y), IDs267/268 andcastID independently confirmed by complete parent54/currentflow. All known local APIs opaque, no networking implementation.
// 0x14012DCF0
void sub_000000014012DCF0(D2UnitStrc*owner,D2UnitStrc*parent,int x,int y){D2MissileStrc p;int retry=1;int tries=0;if(!parent||!owner)return;auto room=UNITS_GetRoom(parent);if(!room)return;while(retry&&tries<4){int dx=(int)(17u-(unsigned)Roll(&parent->seed)%34u);int dy=(int)(17u-(unsigned)Roll(&parent->seed)%34u);if(dx<-1||dx>1||dy<-1){if(!sub_00000001402AB0A0(reinterpret_cast<Room_1402AB0A0*>(room),(int)((unsigned)x+(unsigned)dx),(int)((unsigned)y+(unsigned)dy),4)){x=(int)((unsigned)x+(unsigned)dx);y=(int)((unsigned)y+(unsigned)dy);retry=0;}}++tries;}if(retry)return;memset(&p,0,sizeof p);p.flags=1;p.owner=owner;p.skill=Skill(parent);p.level=Level(parent);p.castId=parent->castId;p.missile=0x267;p.x=x;p.y=y;sub_00000001401316E0(&p,0);p.missile=0x268;sub_00000001401316E0(&p,0);}
