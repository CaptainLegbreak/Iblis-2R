#include "D2Assert.h"
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" char* strchr(const char*,int); // 0x00000001414E0E28
extern "C" void* memset(void*,int,Size);
struct CodeEntry{unsigned code;int index;};
struct CodeLink{CodeEntry*data;Size count;};
struct Tables{char unknown[0x230];CodeLink*componentCodes;};
extern Tables* g_0000000141D259C0[]; // 0x0000000141D259C0
struct MonStats2{char unknown[0x15];unsigned char choiceCounts[16];unsigned char extraChoices;unsigned char components[16][12];};
inline Tables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_0000000141D259C0[2*version];}
// Source-equivalent sorted code lookup; ordinary lower_bound boundary as independently verified250D70.
inline int FindCode(CodeLink*link,unsigned code){auto first=link->data;auto last=first+link->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->code<code)first=middle+1;else last=middle;}if(first!=link->data+link->count&&first->code==code)return first->index;return -1;}
// Actual primary DATATBLS_MakeCompCode, MonsterTbls.cpp2503.
inline void MakeCode(const char*text,char*code){if(!text[0]){code[0]=' ';code[1]=' ';code[2]=' ';code[3]=' ';return;}code[0]=text[0];if(!text[1]){code[1]=' ';code[2]=' ';code[3]=' ';return;}code[1]=text[1];if(!text[2]){code[2]=' ';code[3]=' ';return;}code[2]=text[2];if(!text[3]){code[3]=' ';return;}code[3]=text[3];}
// Full ordinary primary MonsterTbls.cpp2539; modern dataset first arg + verified field offsets.
// 0x000000014026EDE0
void sub_000000014026EDE0(unsigned char version,char*source,MonStats2*record,int offset,int position,int row,int column){
 if(!record||(unsigned)offset>15)return;
 auto tables=GetTables(version);
 char code[4];record->choiceCounts[offset]=0;memset(record->components[offset],-1,12);
 if(!source)return;
 char*next=source;if(*source=='"')next=source+1;
 for(char*tmp=next;*tmp;++tmp)if(*tmp=='"')*tmp=0;
 int count=0;do{char*token=next;next=strchr(next,',');if(next){*next=0;++next;}if(!token||!*token||strlen(token)>4)break;
 MakeCode(token,code);unsigned packed;
 packed=*(unsigned*)code;
 record->components[offset][count]=(unsigned char)FindCode(tables->componentCodes,packed);++count;
 }while(next&&count<12);
 record->choiceCounts[offset]=(unsigned char)count;
 if(offset==15){int total=0;for(int i=0;i<16;++i)if(record->choiceCounts[i]>1)total+=record->choiceCounts[i]-1;if(total>254)total=254;record->extraChoices=(unsigned char)total;}
}

