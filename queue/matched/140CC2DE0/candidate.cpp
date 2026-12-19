struct Setting_00000001400A9650;struct Setting_00000001400A9770;struct Setting_00000001400A4060;
Setting_00000001400A9650* sub_00000001400A9650(); // 0x00000001400A9650
Setting_00000001400A9770* sub_00000001400A9770(); // 0x00000001400A9770
Setting_00000001400A4060* sub_0000000140170F10(); // 0x0000000140170F10
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe*); // 0x0000000140823E40
// iblis: differs actual caller consumes EAX from the verified body's final int Stage::Process tailcall; older definition spells void while retaining this physical return.
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
struct Type{char prefix[0x10];Type* parent;};
Type* sub_000000014067B4F0(); // 0x000000014067B4F0
// iblis: differs observed descriptor pointer return, legacy void() placeholder.
struct Object;
void sub_000000014067BB50(Object*,unsigned char); // 0x000000014067BB50
struct sub_0000000140CFE680_Owner;
void sub_0000000140CFEF60(sub_0000000140CFE680_Owner*); // 0x0000000140CFEF60
struct VTable{void* slots[11];Type*(*GetType)(Widget*);};
// 0x0000000140CC2DE0
void sub_0000000140CC2DE0(Widget* self){*reinterpret_cast<int*>(reinterpret_cast<char*>(self)+0x1E8)=sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A9650()));*reinterpret_cast<int*>(reinterpret_cast<char*>(self)+0x1EC)=sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A9770()));auto toggle=UI_FindDescendantByName(self,"TextToSpeechToggle");if(toggle){auto target=sub_000000014067B4F0();auto type=reinterpret_cast<VTable*>(toggle->virtualTable)->GetType(toggle);while(type){if(type==target){int enabled=sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_0000000140170F10()));sub_000000014067BB50(reinterpret_cast<Object*>(toggle),enabled!=0);break;}type=type->parent;}}sub_0000000140CFEF60(reinterpret_cast<sub_0000000140CFE680_Owner*>(self));}
