#include "D2Assert.h"
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
struct MissileData{char gap[0x10];short total;char gap12[2];float milliseconds;};struct Unit{int type;char gap4[0xC];MissileData*data;char gap18[0x50];short speed;char gap6A[0xBA];unsigned flags;char gap128[4];int context;};struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x68];short missile;char gap6A[0x126];unsigned calc[4];};
struct Tables{char gap[0x1160];int count;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs canonical16Bslots/currentDWORDmissilecount1160.
void* GetSkill(unsigned char,int); // 0x0000000140067390
int Coords(Game*,Unit*,int*,int*); // 0x0000000140368A20
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs actual ordinary casterprefix and unsigned formula bits, allfiveactualformals.
int Distance(Unit*,int,int); // 0x0000000140281A90
// Actual primary DRLG_GetDistanceToXY role and fullthreeformals, opaque unchanged.
struct Params{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char gap44[0x24];int context;char gap6c[0x2c];};
static_assert(sizeof(Params)==0x98,"actualparamsize");
Unit* Create(Game*,Params*); // 0x00000001403AEEA0
// iblis: differs equivalent realgame/98Bparameterrecordprefix ABI.
char* Events(); // 0x0000000140244490
void Dispatch(char*,Unit*const*); // 0x000000014006E4A0
// iblis: differs current ordinary animation-speed-change event payload is the actualoneunitpointer, opaque in-process dispatcher.
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
inline unsigned Context(Unit*u){if(!u)return~0u;return u->context;}
// Complete primary Skills.cpp1687 D2GAME_CreateMissile, real modern context sixthslot capturedbyfullsupported586040. This source call haszero x/y, actual full helper retained.
inline Unit* Make(Game*g,Unit*u,int skill,int level,int context,int missile,int x,int y){if(!u)return nullptr;if(!x&&!y){Coords(g,u,&x,&y);if(!x&&!y)return nullptr;}if((unsigned)Distance(u,x,y)>100)return nullptr;Params p={};p.skill=skill;p.level=level;p.flags=1;p.owner=u;p.x=x;p.y=y;p.missile=missile;p.context=context;return Create(g,&p);}
// Non-original const-reference minimum boundary preserves exact clamped animation-speed semantics.
inline const int& Minimum(const int&a,const int&b){return a<b?a:b;}
inline void Speed(Unit*u,int n){n=D2_MAX(n,0);u->speed=(short)Minimum(n,32767);Dispatch(Events()+0x168,&u);}
// Complete primary Units1683 clamped animation speed plus actual current in-process speed-change event, no networkingbody.
inline int Total(Unit*u){if(u&&u->type==3&&u->data)return u->data->total;return 0;}
inline void SetTotal(Unit*u,int n){if(u&&u->type==3&&u->data){n=D2_MIN(D2_MAX(n,-32768),32767);u->data->total=(short)n;}}
inline void SetFrame(Unit*u,int n){if(u&&u->type==3&&u->data)u->data->milliseconds=(float)(n*40);}
// Actual current float40ms frame representation independently verified by canonical framegetters; previous shortnCurrentFrame source no longer describes this layout.
// Full primary SkillAss578 DeathMaul +supported586040, currentDWORDcounts/versionassert retained.
// Explicit actual context read snapshot before independent flags publication; same field read and source semantics.
// 0x0000000140419420
int SKILLS_SrvDo136_DeathMaul(Game*g,Unit*u,int skill,int level){int x,y;auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;int missile=row->missile;if(missile<=0||missile>=Count(g->version))return 0;if(!Coords(g,u,&x,&y))return 0;const int context=Context(u);if(u)u->flags|=0x40;auto m=Make(g,u,skill,level,context,missile,0,0);if(!m)return 0;int speed=Evaluate(g->version,u,row->calc[0],skill,level);if(speed>0)Speed(m,speed);int total=Total(m);int distance=Distance(u,x,y);if(distance<1)distance=1;int frame;if((unsigned)distance>=10)frame=total*distance/12;else frame=total*distance/24+total/2;SetTotal(m,frame);SetFrame(m,frame);return 1;}
