struct Interface{virtual int QueryInterface(const void*,Interface**);virtual unsigned AddRef();virtual unsigned Release();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual int Get(unsigned,Interface**);};
extern const char g_00000001415579F8[]; // 0x00000001415579F8
extern const char g_0000000141557A18[]; // 0x0000000141557A18
struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
void sub_0000000140B3B830(void*,int,int,int,void*); // 0x0000000140B3B830
struct Owner{char gap[0x10];unsigned selected;char gap14[0xC];Interface* source;};
// Inferred COM-interface selection wrapper. Exact interface identifiers remain marked external data, no invented GUID bytes.
// 0x0000000140B445F0
int sub_0000000140B445F0(Owner* self,unsigned index,int* result){*result=0;Interface* list=nullptr;if(self->source->QueryInterface(g_00000001415579F8,&list)>=0){Interface* item=nullptr;list->Get(index,&item);Interface* selected=nullptr;if(item->QueryInterface(g_0000000141557A18,&selected)>=0){self->selected=index;selected->Release();sub_0000000140B3B830((void*)g_0000000141E37328,3,10,0,nullptr);}list->Release();}return 0;}
