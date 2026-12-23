using U16=unsigned short;
#pragma pack(push,1)
struct Binding{unsigned action;U16 key;unsigned mode;};
#pragma pack(pop)
extern char g_00000001419E95F0[];   // 0x00000001419E95F0
// iblis: differs Typed packed10B binding array view of prior erased char[] storage; native action0/key4/mode6 and138 entries establish the layout.
extern Binding g_00000001419E7830[138]; // 0x00000001419E7830
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int);
// non-original: ordinary output-reference lookup helper retains the incoming default key on a miss, reflecting the actual table-search semantics.
inline void Find(U16&key,Binding*first,Binding*last,unsigned action,unsigned mode){for(auto p=first;reinterpret_cast<long long>(p)<reinterpret_cast<long long>(last);++p){if(p->action==action&&p->mode==mode){key=p->key;return;}}}
// non-original: physical integer return-register view for GetKeyState reads only the specified low16 sign bit; signed table-address comparisons reflect the observed positive user-space range endpoints.
// 0x000000014015C0B0
bool sub_000000014015C0B0(unsigned action,unsigned mode){U16 key=0xffff;if((unsigned)(mode-2)>3)Find(key,(Binding*)g_00000001419E95F0,((Binding*)g_00000001419E95F0)+138,action,mode);else Find(key,g_00000001419E7830,g_00000001419E7830+138,action,mode);U16 vk=key&0xfff;U16 modifier;switch(key&0xf000){case 0x1000:modifier=0x10;break;case 0x2000:modifier=0x11;break;case 0x4000:modifier=0x12;break;default:modifier=0xffff;break;}switch(vk){case 0x100:vk=4;break;case 0x101:vk=5;break;case 0x102:vk=6;break;}return (GetKeyState(vk)&0x8000)&& (modifier==0xffff||(GetKeyState(modifier)&0x8000));}
