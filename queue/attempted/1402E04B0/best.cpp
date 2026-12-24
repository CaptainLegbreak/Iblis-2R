#include "D2Assert.h"
struct ItemData{char prefix[0x34];int fileIndex;char gap38[10];unsigned short rarePrefix,rareSuffix;char gap46[2];unsigned short prefixId[3],suffixId[3];};
struct Unit{unsigned type;char gap4[12];ItemData*data;};struct Owner{Unit*unit;Unit*Current()const{return unit;}};
inline ItemData* GetData(Unit*u){return (u&&u->type==4&&u->data)?u->data:nullptr;}
inline void Prefix(Unit*u,unsigned short value,int i){if(auto data=GetData(u))data->prefixId[i]=value;}
inline void Suffix(Unit*u,unsigned short value,int i){if(auto data=GetData(u))data->suffixId[i]=value;}
inline void RarePrefix(Unit*u,unsigned short value){if(auto data=GetData(u))data->rarePrefix=value;}
inline void RareSuffix(Unit*u,unsigned short value){if(auto data=GetData(u))data->rareSuffix=value;}
inline void File(Unit*u,int index){D2_ASSERT(u);D2_ASSERT(u->type==4);D2_ASSERT(u->data);u->data->fileIndex=index;}
// 0x1402E04B0
void sub_00000001402E04B0(Owner*self){Prefix(self->Current(),0,0);Suffix(self->Current(),0,0);Prefix(self->Current(),0,1);Suffix(self->Current(),0,1);Prefix(self->Current(),0,2);Suffix(self->Current(),0,2);RarePrefix(self->Current(),0);RareSuffix(self->Current(),0);File(self->Current(),-1);}
