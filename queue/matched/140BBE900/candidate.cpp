struct Interface{virtual int QueryInterface(const void*,Interface**);virtual unsigned AddRef();virtual unsigned Release();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual int Get(unsigned,Interface**);};
extern const char g_00000001415E59F8[]; // 0x00000001415E59F8
extern const char g_00000001415E5A18[]; // 0x00000001415E5A18
struct HWND__;
extern HWND__* g_0000000141F26598;   // 0x0000000141F26598
void sub_0000000140BB57A0(void*,int,int,int,void*); // 0x0000000140BB57A0
struct Owner{char gap[0x10];unsigned selected;char gap14[0xC];Interface* source;};
// Inferred COM-interface selection wrapper. Exact interface identifiers remain marked external data, no invented GUID bytes.
// 0x0000000140BBE900
int sub_0000000140BBE900(Owner* self,unsigned index,int* result){*result=0;Interface* list=nullptr;if(self->source->QueryInterface(g_00000001415E59F8,&list)>=0){Interface* item=nullptr;list->Get(index,&item);Interface* selected=nullptr;if(item->QueryInterface(g_00000001415E5A18,&selected)>=0){self->selected=index;selected->Release();sub_0000000140BB57A0((void*)g_0000000141F26598,3,10,0,nullptr);}list->Release();}return 0;}
