using U16=unsigned short;
#pragma pack(push,1)
struct Binding{unsigned action;U16 key;unsigned type;};
#pragma pack(pop)
struct Input{char prefix[16];unsigned key;char gap14[4];bool down,repeat;};
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int);
inline U16 Modifier(U16 key){switch(key&0xf000){case 0x1000:return 16;case 0x2000:return 17;case 0x4000:return 18;default:return 0xffff;}}
inline U16 ModifierMask(U16 vk){switch(vk){case 16:return 0x1000;case 17:return 0x2000;case 18:return 0x4000;default:return 0;}}
// 0x000000014012A190
bool sub_000000014012A190(const Binding*binding,const Input*input,U16 modifiers){bool match=false;switch(binding->type){case 0:case 1:case 6:{U16 key=binding->key&0xfff;U16 modifier=Modifier(binding->key);U16 mask;if(key!=input->key)goto Mismatch;mask=ModifierMask(modifier);if((modifiers&mask)!=0||(modifier==0xffff&&modifiers==0)||modifiers==0xf000){match=true;break;}Mismatch:match=false;break;}case 2:match=binding->key==input->key&&!input->repeat&&!input->down;break;case 3:match=binding->key==input->key&&!input->repeat&&input->down;break;case 4:match=binding->key==input->key&&input->repeat&&!input->down;break;case 5:match=binding->key==input->key&&input->repeat&&input->down;break;}if(binding->type==6){int state=GetKeyState(17);match&=(unsigned)state>>15;}return match&&binding->action<=68;}
