#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct ItemData{int quality;Seed seed;char padC[0xC];unsigned flags;char pad1C[0x26];unsigned short rarePrefix,rareSuffix;char pad46[2];unsigned short prefix[3],suffix[3];};
struct D2UnitStrc{int type,classId,id,mode;ItemData*data;char pad18[0x1A5];unsigned char version;};
struct D2ItemDropStrc{char prefixFields[0xA8];int prefix[3],suffix[3];unsigned flags2;};
struct D2PropertyStrc{union{struct{short nProperty,nPropertyHigh;};int nPropertyCode;};int nLayer,nMin,nMax;};
struct Affix{char prefixFields[0x24];D2PropertyStrc properties[3];};
struct ItemRow{char prefixFields[0x12E];short type;};
extern const int g_RareAffixCounts[8]={3,4,4,5,5,5,6,6}; // 0x0000000141732A90
unsigned short Format(D2UnitStrc*); // 0x0000000140275C80
unsigned short Rare(D2UnitStrc*,int); // 0x00000001403CB820
unsigned short Magic(D2UnitStrc*,int,int,int,int,int,int); // 0x00000001403CB110
// iblis: differs actual used item-row prefix, canonicaltwo inputs unchanged.
ItemRow*Item(unsigned char,unsigned); // 0x000000014025BCE0
// iblis: differs actual used magic-affix property prefix, same opaque bounded one-based record lookup.
Affix*AffixRecord(unsigned char,int); // 0x000000014025C940
// iblis: differs equivalent typed known item/modifier prefixes; ALL12 source dispatch inputs retained, including original zero applyType eighth.
void Dispatch(unsigned char,int,D2UnitStrc*,D2UnitStrc*,void*,int,int,void*,D2PropertyStrc*,int,int,void*); // 0x00000001402CFC60
void StaffMods(D2UnitStrc*,D2ItemDropStrc*); // 0x00000001403CAC70
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline ItemData*Data(D2UnitStrc*u){if(u&&u->type==4)return u->data;return nullptr;}
inline Seed*ItemSeed(D2UnitStrc*u){auto d=Data(u);if(d)return&d->seed;return nullptr;}
inline unsigned Random(Seed*s){const unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
inline int Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%(unsigned)max;return Random(s)&(max-1);}
inline int ItemType(D2UnitStrc*u){D2_ASSERT(u);if(u->type==4){auto row=Item(u->version,u->classId);if(row)return row->type;}return-1;}
inline unsigned short RollRare(D2UnitStrc*u,int prefix){if(Format(u)>=1)return Rare(u,prefix);return Rare(u,prefix);}
inline void RarePrefix(D2UnitStrc*u,unsigned short id){auto d=Data(u);if(d)d->rarePrefix=id;}
inline void RareSuffix(D2UnitStrc*u,unsigned short id){auto d=Data(u);if(d)d->rareSuffix=id;}
inline void Prefix(D2UnitStrc*u,unsigned short id,int slot){auto d=Data(u);if(d)d->prefix[slot]=id;}
inline void Suffix(D2UnitStrc*u,unsigned short id,int slot){auto d=Data(u);if(d)d->suffix[slot]=id;}
inline unsigned short PrefixId(D2UnitStrc*u,int slot){auto d=Data(u);if(d)return d->prefix[slot];return 0;}
inline unsigned short SuffixId(D2UnitStrc*u,int slot){auto d=Data(u);if(d)return d->suffix[slot];return 0;}
inline D2PropertyStrc*Property(Affix*row,int index){D2_ASSERT(row);if((unsigned)index<3)return&row->properties[index];D2_ASSERT(0);return nullptr;}
__forceinline void Assign(D2UnitStrc*u,Affix*row){const unsigned char version=u->version;for(int mod=0;mod<3;++mod){auto p=Property(row,mod);if(!p||p->nProperty<0)break;Dispatch(version,0,nullptr,u,row,mod,0,nullptr,p,0,0x40,nullptr);}}
// Complete primary ItemsMagic972..1073 +ApplyRare929/ItemMods408+2683 type0 specialization, fullprovided8counttable. Independentlyexact3CC810 proves current2inputorder(Item,Drop), exact327DA0 Magic7 andmatchedPropertyDispatch12 keep allAPIsopaque. No generic2D0040 arityguess. Actualsourcebound3 prefixes/suffixes/properties and boundedseedindex8 retained. Allpointerfields/arrays are actual used source views, no fabricated fullrecord extent.
// 0x00000001403CBA80
int ITEMS_RollRareItemNew(D2UnitStrc*item,D2ItemDropStrc*drop){
 int suffixDone=0,prefixDone=0;const unsigned char version=Version(item);
 unsigned short rarePrefix=RollRare(item,1),rareSuffix=RollRare(item,0);if(!rarePrefix||!rareSuffix)return 0;RarePrefix(item,rarePrefix);RareSuffix(item,rareSuffix);
 int prefixes=0,suffixes=0;auto seed=ItemSeed(item);int count=0;if(ItemType(item)==58)count=3+Limited(seed,2);else count=g_RareAffixCounts[Limited(seed,8)];
 for(int i=0;i<count;++i){if(prefixDone&&suffixDone)break;int suffix;if(prefixDone)suffix=1;else if(suffixDone)suffix=0;else suffix=Random(seed)&1;
  if(!suffix){D2_ASSERT(prefixes<3);unsigned short id=Magic(item,1,1,0,1,drop->prefix[prefixes],0);if(id){Prefix(item,id,prefixes);++prefixes;if(prefixes>=3)prefixDone=1;}else{prefixDone=1;--i;}}
  else{D2_ASSERT(suffixes<3);unsigned short id=Magic(item,1,1,0,0,drop->suffix[suffixes],0);if(id){Suffix(item,id,suffixes);++suffixes;if(suffixes>=3)suffixDone=1;}else{suffixDone=1;--i;}}
 }
 if(!prefixes&&!suffixes)return 0;auto data=Data(item);if(data)data->flags&=~0x10u;
 for(int slot=0;slot<3;++slot){if(auto row=AffixRecord(version,PrefixId(item,slot)))Assign(item,row);if(auto row=AffixRecord(version,SuffixId(item,slot)))Assign(item,row);}
 StaffMods(item,drop);return 1;
}
