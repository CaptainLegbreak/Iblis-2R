struct Setting_0000000140098A80;struct Setting_0000000140098BA0;struct Setting_0000000140093760;
Setting_0000000140098A80* sub_0000000140098A80(); // 0x0000000140098A80
Setting_0000000140098BA0* sub_0000000140098BA0(); // 0x0000000140098BA0
Setting_0000000140093760* sub_0000000140142770(); // 0x0000000140142770
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe*); // 0x00000001407B2D20
// iblis: differs actual caller consumes EAX from the verified body's final int Stage::Process tailcall; older definition spells void while retaining this physical return.
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x00000001405F7CC0
struct Type{char prefix[0x10];Type* parent;};
Type* sub_000000014060BB50(); // 0x000000014060BB50
// iblis: differs observed descriptor pointer return, legacy void() placeholder.
struct Object;
void sub_000000014060C1B0(Object*,unsigned char); // 0x000000014060C1B0
struct sub_0000000140C7B880_Owner;
void sub_0000000140C7C160(sub_0000000140C7B880_Owner*); // 0x0000000140C7C160
struct VTable{void* slots[11];Type*(*GetType)(Widget*);};
// 0x0000000140C47CF0
void sub_0000000140C47CF0(Widget* self){*reinterpret_cast<int*>(reinterpret_cast<char*>(self)+0x1E0)=sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140098A80()));*reinterpret_cast<int*>(reinterpret_cast<char*>(self)+0x1E4)=sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140098BA0()));auto toggle=UI_FindDescendantByName(self,"TextToSpeechToggle");if(toggle){auto target=sub_000000014060BB50();auto type=reinterpret_cast<VTable*>(toggle->virtualTable)->GetType(toggle);while(type){if(type==target){int enabled=sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140142770()));sub_000000014060C1B0(reinterpret_cast<Object*>(toggle),enabled!=0);break;}type=type->parent;}}sub_0000000140C7C160(reinterpret_cast<sub_0000000140C7B880_Owner*>(self));}
