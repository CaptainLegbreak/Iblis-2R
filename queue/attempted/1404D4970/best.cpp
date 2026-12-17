#include <cstring>
struct String_140035890 {char* pData;unsigned __int64 nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CEC0(String_140035890*,unsigned __int64); // 0x000000014005CEC0
// non-original: inferred larger inline string specialization; metadata prefix matches canonical engine String.
struct String_1404D4970 {char* pData;unsigned __int64 nSize,nCapacity;char aBuffer[128];String_1404D4970(const char*);};
// 0x00000001404D4970
String_1404D4970::String_1404D4970(const char* text){auto self=this;
 self->nSize=0;self->pData=self->aBuffer;self->nCapacity=0x800000000000000full;self->pData[0]=0;
 unsigned __int64 length=0;
 if(*text){length=strlen(text);self->nCapacity|=0x7f;sub_000000014005CEC0((String_140035890*)self,length);if(length)memcpy(self->pData,text,length);}
 else{self->nCapacity|=0x7f;sub_000000014005CEC0((String_140035890*)self,0);}
 self->pData[length]=0;self->nSize=length;
}


