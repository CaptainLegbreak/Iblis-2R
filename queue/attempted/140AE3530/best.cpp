extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
struct Owner_140AE3530;
struct Context_140AE3530;
struct Operation_140AE3530{char unknown[0x10];void* value;char gap[8];void(*callback)(void*,Owner_140AE3530*,Context_140AE3530*);void* user;void* event;int result,detail;unsigned char flags;};
struct Owner_140AE3530{char unknown[0xA28];char* reader;};
int sub_0000000140AE7770(void*,Context_140AE3530*,int*,int); // 0x0000000140AE7770
int sub_0000000140AECB60(void*,Operation_140AE3530*,Context_140AE3530*,void**,bool); // 0x0000000140AECB60
// Inferred asynchronous completion: reader probe, optional fallback, publish result and notify callback.
// 0x0000000140AE3530
void sub_0000000140AE3530(Operation_140AE3530* self,Owner_140AE3530* owner,Context_140AE3530* context){unsigned char flag=self->flags&1;int detail=0;int result=sub_0000000140AE7770(owner->reader+8,context,&detail,0);if(!result&&!flag)result=sub_0000000140AECB60((char*)owner+0x58,self,context,&self->value,true);self->result=result;self->detail=detail;auto callback=self->callback;auto user=self->user;SetEvent(self->event);if(callback)callback(user,owner,context);}
