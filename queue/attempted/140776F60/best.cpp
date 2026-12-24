extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned int,unsigned long,const char*,int,wchar_t*,int);
void*sub_0000000140771E50(unsigned long long,unsigned long long,int); // 0x0000000140771E50
using AllocHook_7E8080=void*(*)(unsigned long long,unsigned long long,int);
extern AllocHook_7E8080 g_0000000141CF8060; // 0x0000000141CF8060
struct Wide_7E8080{wchar_t*data;wchar_t storage[512];Wide_7E8080(const char*);};
// Non-original observed UTF8 conversion constructor and aligned allocation hook ABI.
// 0x0000000140776F60
Wide_7E8080::Wide_7E8080(const char*text){auto p=this;int count=MultiByteToWideChar(65001,0,text,-1,nullptr,0);if(count>=0){if((unsigned int)count>512){auto size=(unsigned long long)(long long)count*2;if(!size){p->data=nullptr;return;}auto alloc=g_0000000141CF8060;auto data=alloc?alloc(size,8,0):sub_0000000140771E50(size,8,0);p->data=(wchar_t*)data;if(data)MultiByteToWideChar(65001,0,text,-1,p->data,count);else return;}else{p->data=p->storage;MultiByteToWideChar(65001,0,text,-1,p->data,count);}}return;}

