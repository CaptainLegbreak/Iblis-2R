struct Result_140A60AB0{short code;int detail;Result_140A60AB0(int hr){switch(hr){case 0:code=0x400;break;case (int)0x8007000E:code=0x402;break;case (int)0x887A0001:case (int)0x887A0005:case (int)0x887A0006:case (int)0x887A0007:case (int)0x887A0020:code=0x403;break;default:code=0x401;break;}detail=hr;}};
struct Device_140A60AB0{char unknown[0xE0];void* device;};
typedef int(*Create_140A60AB0)(void*,int,const void*,void**);
extern const char g_000000014176A8F0[]; // 0x000000014176A8F0
struct Factory_140A60AB0{void* unused;void* object;void* device;Result_140A60AB0 Create(Create_140A60AB0,void*,Device_140A60AB0*,int,void**);};
// Inferred HRESULT conversion helper, returning an engine result value.
// Inferred HRESULT-to-engine result adapter around the observed device function pointer.
// 0x0000000140A60AB0
Result_140A60AB0 Factory_140A60AB0::Create(Create_140A60AB0 create,void*,Device_140A60AB0* source,int type,void** output){device=source->device;int hr=create(source->device,type,g_000000014176A8F0,&object);Result_140A60AB0 result(hr);*output=object;return result;}

