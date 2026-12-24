#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct ItemData{int quality;Seed seed;char padC[0xC];unsigned flags;char pad1C[0x26];unsigned short rarePrefix,rareSuffix;char pad46[2];unsigned short prefix[3],suffix[3];};
struct D2UnitStrc{int type,classId,id,mode;ItemData*data;char pad18[0x1A5];unsigned char version;};
struct D2ItemDropStrc{char prefixFields[0xA8];int prefix[3],suffix[3];unsigned flags2;};
struct D2PropertyStrc{union{struct{short nProperty,nPropertyHigh;};int nPropertyCode;};int nLayer,nMin,nMax;};
struct Affix{char prefixFields[0x24];D2PropertyStrc properties[3];char pad54[8];int group;};
struct ItemRow{char prefixFields[0x12E];short type;};
unsigned short Format(D2UnitStrc*); // 0x000000014022EFB0
unsigned short Rare(D2UnitStrc*,int); // 0x000000014037FBA0
int Magic(D2UnitStrc*,int,int,int,int,int); // 0x000000014037FB20
// iblis: differs actual used item-row prefix, canonicaltwo inputs unchanged.
ItemRow*Item(unsigned char,unsigned); // 0x0000000140214DE0
// iblis: differs actual used magic-affix property prefix, same opaque bounded one-based record lookup.
Affix*AffixRecord(unsigned char,int); // 0x0000000140215A40
// iblis: differs equivalent typed known item/modifier prefixes; ALL12 source dispatch inputs retained, including original zero applyType eighth.
void Dispatch(unsigned char,int,D2UnitStrc*,D2UnitStrc*,void*,int,int,void*,D2PropertyStrc*,int,int,void*); // 0x0000000140286440
void StaffMods(D2UnitStrc*,D2ItemDropStrc*); // 0x000000014037EFC0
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
__forceinline bool HasAffix(D2UnitStrc*item,unsigned short id,int prefix,unsigned char version){
 for(int slot=0;slot<3;++slot){unsigned short current=prefix?PrefixId(item,slot):SuffixId(item,slot);if(auto existing=AffixRecord(version,current)){auto rolled=AffixRecord(version,id);if(id==current||rolled->group==existing->group)return true;}}return false;
}
// Complete primary ItemsMagic1105..1206, HasAffix1076 and ApplyRare929. Actual two inputs independently exact3CC810. Magic dispatch6 independently matched3CB7A0; retains original requireSpawnable=1 even its unused slot. Positive returned IDs derive from bounded affix-table indices in complete old/new roll algorithms; lookup uses same captured item dataset. Fixed prefix/suffix capacities3 and affixCount<=6 are retained. No arbitrary defaults/array extents or generic AssignProperty arity assumption.
// 0x0000000140380470
int ITEMS_RollLegacyRareItem(D2UnitStrc*item,D2ItemDropStrc*drop){
 const unsigned short rarePrefix=RollRare(item,1),rareSuffix=RollRare(item,0);if(!rarePrefix||!rareSuffix)return 0;
 const unsigned char version=Version(item);RarePrefix(item,rarePrefix);RareSuffix(item,rareSuffix);
 int prefixes=0,suffixes=0;auto seed=ItemSeed(item);unsigned count=ItemType(item)==58?3+Limited(seed,2):4+Limited(seed,3);
 for(unsigned i=0;i<count;++i){int suffix=Random(seed)&1;if(prefixes==3)suffix=1;else if(suffixes==3)suffix=0;
  if(!suffix){int attempt=0;while(1){const unsigned short id=(unsigned short)Magic(item,1,1,0,1,0);if(!id)break;if(HasAffix(item,id,1,version)){if(attempt++>250){Prefix(item,0,prefixes);break;}}else{Prefix(item,id,prefixes);++prefixes;break;}}}
  else{int attempt=0;while(1){const unsigned short id=(unsigned short)Magic(item,1,1,0,0,0);if(!id)break;if(HasAffix(item,id,0,version)){if(attempt++>250){Suffix(item,0,suffixes);break;}}else{Suffix(item,id,suffixes);++suffixes;break;}}}
 }
 if(!prefixes&&!suffixes)return 0;auto data=Data(item);if(data)data->flags&=~0x10u;
 for(int slot=0;slot<3;++slot){if(auto row=AffixRecord(version,PrefixId(item,slot)))Assign(item,row);if(auto row=AffixRecord(version,SuffixId(item,slot)))Assign(item,row);}
 StaffMods(item,drop);return 1;
}
