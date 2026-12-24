using U16=unsigned short;
#pragma pack(push,1)
struct Binding{unsigned action;U16 key;unsigned mode;};
#pragma pack(pop)
extern Binding g_00000001418FA580[138]; // 0x00000001418FA580
extern Binding g_00000001418F87D0[138]; // 0x00000001418F87D0
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int);
// non-original: ordinary output-reference lookup helper retains the incoming default key on a miss, reflecting the actual table-search semantics.
inline void Find(U16&key,Binding*first,Binding*last,unsigned action,unsigned mode){for(auto p=first;reinterpret_cast<long long>(p)<reinterpret_cast<long long>(last);++p){if(p->action==action&&p->mode==mode){key=p->key;return;}}}
// non-original: physical integer return-register view for GetKeyState reads only the specified low16 sign bit; signed table-address comparisons reflect the observed positive user-space range endpoints.
// 0x0000000140131090
bool sub_0000000140131090(unsigned action,unsigned mode){U16 key=0xffff;if((unsigned)(mode-2)>3)Find(key,g_00000001418FA580,g_00000001418FA580+138,action,mode);else Find(key,g_00000001418F87D0,g_00000001418F87D0+138,action,mode);U16 vk=key&0xfff;U16 modifier;switch(key&0xf000){case 0x1000:modifier=0x10;break;case 0x2000:modifier=0x11;break;case 0x4000:modifier=0x12;break;default:modifier=0xffff;break;}switch(vk){case 0x100:vk=4;break;case 0x101:vk=5;break;case 0x102:vk=6;break;}return (GetKeyState(vk)&0x8000)&& (modifier==0xffff||(GetKeyState(modifier)&0x8000));}
