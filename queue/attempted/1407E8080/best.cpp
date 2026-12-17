extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned int,unsigned long,const char*,int,wchar_t*,int);
void*sub_00000001407E2F70(unsigned long long,unsigned long long,int); // 0x00000001407E2F70
using AllocHook_7E8080=void*(*)(unsigned long long,unsigned long long,int);
extern AllocHook_7E8080 g_0000000141DE7268; // 0x0000000141DE7268
struct Wide_7E8080{wchar_t*data;wchar_t storage[512];Wide_7E8080(const char*);};
// Non-original observed UTF8 conversion constructor and aligned allocation hook ABI.
// 0x00000001407E8080
Wide_7E8080::Wide_7E8080(const char*text){auto p=this;int count=MultiByteToWideChar(65001,0,text,-1,nullptr,0);if(count>=0){if((unsigned int)count>512){auto size=(unsigned long long)(long long)count*2;if(!size){p->data=nullptr;return;}auto alloc=g_0000000141DE7268;auto data=alloc?alloc(size,8,0):sub_00000001407E2F70(size,8,0);p->data=(wchar_t*)data;if(data)MultiByteToWideChar(65001,0,text,-1,p->data,count);else return;}else{p->data=p->storage;MultiByteToWideChar(65001,0,text,-1,p->data,count);}}return;}

