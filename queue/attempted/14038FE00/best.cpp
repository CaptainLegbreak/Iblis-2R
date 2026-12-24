// Complete primaryObjMode1961 +supportedunpaired595270 ordinary monster-shrine eligibility predicate. This standalone routine performs no protection/network work; no nearest-search helper imported.
struct MonRecord{char gap[0x3c];unsigned flags;char tail[0x1bc];};struct Mon2Record{char gap[0xb];unsigned char height;char gapC[0xe4];unsigned char modeFlags;char tail[0x10b];};struct MonData{MonRecord*record;char gap8[0x12];unsigned short typeFlags;};
struct Unit{int type,classId,id;unsigned mode;MonData*data;char gap18[0x1a5];unsigned char version;};
int Aligned(Unit*,Unit*); // 0x000000014020FD60
int Alignment(Unit*); // 0x000000014020F240
// iblis: differs same canonical Unit/stat prefix, source alignment return unchanged.
Mon2Record* Mon2(unsigned char,int); // 0x0000000140067150
// iblis: differs exact1FC linked MonStats2 record livefieldsB/F0, same pointer ABI.
MonRecord* MonStats(unsigned char,int); // 0x00000001400670E0
// iblis: differs actual1FC MonStats record flags3C.
inline int Type(Unit*u){return u?u->type:6;}
inline int MonsterDead(Unit*u){if(Type(u)!=1)return false;return u->mode==0||u->mode==12;}
inline int ModeFlag(unsigned char version,int id,int mode){auto record=Mon2(version,id);return record&&(record->modeFlags&(1u<<mode))!=0;}
// Modern nullable monster-record access: target contains no CmnAccess assertion tails; all type/data/record checks remain.
inline MonData* DataOf(Unit*u){return(u&&Type(u)==1)?u->data:nullptr;}
inline MonRecord* RecordOf(Unit*u){auto data=DataOf(u);if(!data)return nullptr;return data->record;}
inline int PrimeEvil(Unit*u){if(!u||u->type!=1)return false;auto record=MonStats(u->version,u->classId);if(!record)return 0;return record->flags&0x80;}
inline bool Unique(Unit*u,bool includeSuper){auto data=DataOf(u);if(!data)return false;auto flags=data->typeFlags;if(flags&15)return true;if(includeSuper&&(flags&16))return true;return false;}
inline bool HasFlag(Unit*u,unsigned short mask){auto data=DataOf(u);if(!data)return false;return(data->typeFlags&mask)!=0;}
// 0x000000014038FE00
int OBJMODE_IsMonsterShrineCandidate(unsigned char dataset,Unit*monster,Unit*other){if(monster==other)return 0;if(Type(monster)!=1)return 0;if(Aligned(other,monster)==1)return 0;if(Alignment(monster)!=0)return 0;if(MonsterDead(monster))return 0;unsigned mode=monster->mode;if(mode!=1&&mode!=2)return 0;if(!ModeFlag(dataset,monster->classId,2))return 0;auto second=Mon2(dataset,monster->classId);if(!second||!second->height)return 0;auto record=RecordOf(monster);if(!record)return 0;if(record->flags&0x40)return 0;if(PrimeEvil(monster))return 0;if(Unique(monster,true))return 0;if(HasFlag(monster,0x600))return 0;return 1;}
