struct Result_1409EDD70{short code;int detail;Result_1409EDD70(int hr){switch(hr){case 0:code=0x400;break;case (int)0x8007000E:code=0x402;break;case (int)0x887A0001:case (int)0x887A0005:case (int)0x887A0006:case (int)0x887A0007:case (int)0x887A0020:code=0x403;break;default:code=0x401;break;}detail=hr;}};
struct Device_1409EDD70{char unknown[0xE0];void* device;};
typedef int(*Create_1409EDD70)(void*,int,const void*,void**);
extern const char g_000000014167D6D0[]; // 0x000000014167D6D0
struct Factory_1409EDD70{void* unused;void* object;void* device;Result_1409EDD70 Create(Create_1409EDD70,void*,Device_1409EDD70*,int,void**);};
// Inferred HRESULT conversion helper, returning an engine result value.
// Inferred HRESULT-to-engine result adapter around the observed device function pointer.
// 0x00000001409EDD70
Result_1409EDD70 Factory_1409EDD70::Create(Create_1409EDD70 create,void*,Device_1409EDD70* source,int type,void** output){device=source->device;int hr=create(source->device,type,g_000000014167D6D0,&object);Result_1409EDD70 result(hr);*output=object;return result;}

