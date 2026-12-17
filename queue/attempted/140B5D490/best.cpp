extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
struct Owner_140B5D490;
struct Context_140B5D490;
struct Operation_140B5D490{char unknown[0x10];void* value;char gap[8];void(*callback)(void*,Owner_140B5D490*,Context_140B5D490*);void* user;void* event;int result,detail;unsigned char flags;};
struct Owner_140B5D490{char unknown[0xA28];char* reader;};
int sub_0000000140B616D0(void*,Context_140B5D490*,int*,int); // 0x0000000140B616D0
int sub_0000000140B66AD0(void*,Operation_140B5D490*,Context_140B5D490*,void**,bool); // 0x0000000140B66AD0
// Inferred asynchronous completion: reader probe, optional fallback, publish result and notify callback.
// 0x0000000140B5D490
void sub_0000000140B5D490(Operation_140B5D490* self,Owner_140B5D490* owner,Context_140B5D490* context){unsigned char flag=self->flags&1;int detail=0;int result=sub_0000000140B616D0(owner->reader+8,context,&detail,0);if(!result&&!flag)result=sub_0000000140B66AD0((char*)owner+0x58,self,context,&self->value,true);self->result=result;self->detail=detail;auto callback=self->callback;auto user=self->user;SetEvent(self->event);if(callback)callback(user,owner,context);}
