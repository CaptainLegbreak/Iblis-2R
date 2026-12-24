#include "D2Assert.h"
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" Size strcspn(const char*,const char*);
int sub_00000001414E7C80(const char*); // 0x00000001414E7C80
struct Pair_140761FF0{unsigned nKey;int nValue;};
struct Table_140761FF0{Pair_140761FF0*pEntries;Size nCount;};
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
int sub_00000001407622C0(void*,const char*); // 0x00000001407622C0
// iblis: differs full primary FOG_GetLinkIndex returns int and current caller MOVSXD/TEST EAX consumes full32bits; preserve current actual ABI instead of unrelated short inference, no callee-body/clobber claim.
struct Input{unsigned short flags,item,id;unsigned char quality,quantity;};
struct Unique{char toCode[0x28];unsigned code;char toEnd[348-0x2C];};
struct SetItem{char toCode[0x28];unsigned code;char toEnd[460-0x2C];};
struct Item{char data[448];};
struct Tables{char toItemLink[0x258];Table_140761FF0*itemLink;char toType[0x1360-0x260];Table_140761FF0*typeLink;char toSetLink[0x13C0-0x1368];void*setLink;SetItem*setRows;char toUnique[0x13E0-0x13D0];void*uniqueLink;Unique*uniqueRows;char toItems[0x15C0-0x13F0];Item*items;};
struct D2DataTablesSlotStrc{Tables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Full actual primary padded-code helper, HoradricCube_00668510.cpp.
inline unsigned Code(const char*t){unsigned result;char*c=(char*)&result;if(!t[0]){c[0]=' ';c[1]=' ';c[2]=' ';c[3]=' ';return result;}c[0]=t[0];if(!t[1]){c[1]=' ';c[2]=' ';c[3]=' ';return result;}c[1]=t[1];if(!t[2]){c[2]=' ';c[3]=' ';return result;}c[2]=t[2];c[3]=t[3]?t[3]:' ';return result;}
inline char*Strip(char*t){if(*t=='"')++t;for(char*p=t;*p;++p)if(*p=='"')*p=0;return t;}
inline char*Next(char**p,const char*set){char*t=*p;*p+=strcspn(t,set);if(**p){**p=0;++*p;}else *p=nullptr;return t;}
// Non-original literal comparison view of the same source strcmp predicates; exits at first mismatch including NUL, no reads past the matching literal terminator.
template<Size N> inline bool Equal(const char*t,const char(&literal)[N]){Size i=0;do{if(t[i]!=literal[i])return false;++i;}while(i<N);return true;}
// Current retail source uses ASCII-only case folding for the literal any. This labelled equivalent view has no locale/runtime helper/body claim.
inline unsigned char Lower(unsigned char c){return (unsigned)((int)(signed char)c-'A')<=25?(unsigned char)(c+32):c;}
inline bool Any(const char*a,const char*b){int x,y;do{x=Lower(*a++);y=Lower(*b++);}while(x&&x==y);return x==y;}
// Complete primary ItemTbls669 GetItemRecordFromItemCode; modern448-byte item rows.
inline Item*FindItem(unsigned char v,unsigned code,int*id){auto t=GetTables(v);int n=sub_0000000140761FF0(t->itemLink,code);if(n<0){*id=0;return nullptr;}*id=n;return &t->items[n];}
inline bool UniqueOrSet(unsigned char v,Tables*t,Input*out,char*text,int*base){int id=-1;if(t->uniqueLink)id=sub_00000001407622C0(t->uniqueLink,text);if(id>=0){auto row=&t->uniqueRows[id];FindItem(v,row->code,base);out->flags|=0x41;out->quality=7;out->id=(unsigned short)(id+1);out->item=(unsigned short)*base;return true;}int set=-1;if(t->setLink)set=sub_00000001407622C0(t->setLink,text);if(set<0)return false;auto row=&t->setRows[set];FindItem(v,row->code,base);out->flags|=0x41;out->quality=5;out->id=(unsigned short)(set+1);out->item=(unsigned short)*base;return true;}
// Complete primary HoradricCube_00668510.cpp293 InputParser; modern dataset and identified flag added.
// 0x00000001402A5060
int sub_00000001402A5060(unsigned char version,Input*out,char*text){
 text=Strip(text);if(!*text)return 1;char*next=text;Next(&next,",");
 bool any=false;if(strlen(text)<=4&&Any(text,"any")){out->flags|=1;out->item=0xFFFF;any=true;}
 auto tables=GetTables(version);
 if(!any){int id=-1;if(strlen(text)<=4)id=sub_0000000140761FF0(tables->typeLink,Code(text));if(id>=0){out->flags|=2;out->item=(unsigned short)id;}
 else{int base;if(strlen(text)<=4&&FindItem(version,Code(text),&base)){out->flags|=1;out->item=(unsigned short)base;}else if(!UniqueOrSet(version,tables,out,text,&base))return 0;}}
 while(next){char*modifier=Next(&next,"=,");if(!modifier)return 1;
 if(Equal(modifier,"qty")){char*t=Next(&next,",");out->quantity=(unsigned char)sub_00000001414E7C80(t);}
 else if(Equal(modifier,"low"))out->quality=1;
 else if(Equal(modifier,"nor"))out->quality=2;
 else if(Equal(modifier,"hiq"))out->quality=3;
 else if(Equal(modifier,"mag"))out->quality=4;
 else if(Equal(modifier,"set"))out->quality=5;
 else if(Equal(modifier,"rar"))out->quality=6;
 else if(Equal(modifier,"uni"))out->quality=7;
 else if(Equal(modifier,"crf"))out->quality=8;
 else if(Equal(modifier,"tmp"))out->quality=9;
 else if(Equal(modifier,"nos"))out->flags|=4;
 else if(Equal(modifier,"sock"))out->flags|=8;
 else if(Equal(modifier,"noe"))out->flags|=0x20;
 else if(Equal(modifier,"eth"))out->flags|=0x10;
 else if(Equal(modifier,"upg"))out->flags|=0x80;
 else if(Equal(modifier,"bas"))out->flags|=0x100;
 else if(Equal(modifier,"exc"))out->flags|=0x200;
 else if(Equal(modifier,"eli"))out->flags|=0x400;
 else if(Equal(modifier,"nru"))out->flags|=0x800;
 else if(Equal(modifier,"id"))out->flags|=0x1000;
 else return 1;
 }
 return 1;
}
