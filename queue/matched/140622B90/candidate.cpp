struct Type{char prefix[0x10];Type* parent;};
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x00000001405F7CC0
Type* sub_00000001406063D0(); // 0x00000001406063D0
// iblis: differs actual returned type descriptor pointer, legacy void() placeholder.
struct Target_0000000140C373F0;
void sub_0000000140607800(Target_0000000140C373F0*); // 0x0000000140607800
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001400648B0(void*,const char*,unsigned long long); // 0x00000001400648B0
// iblis: differs the verified tree has it as the string's assignment operator; this unit only passes the storage
struct VTable{void* slots[11];Type*(*GetType)(Widget*);};
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
inline unsigned long long Length_140622B90(const char* sz)
{
    return *sz ? strlen(sz) : 0;
}
// 0x0000000140622B90
void sub_0000000140622B90(Widget* owner,const char* text){auto prompt=UI_FindDescendantByName(owner,"Prompt");if(prompt){auto target=sub_00000001406063D0();auto type=reinterpret_cast<VTable*>(prompt->virtualTable)->GetType(prompt);while(type){if(type==target){sub_00000001400648B0(reinterpret_cast<char*>(prompt)+0x88,text,Length_140622B90(text));sub_0000000140607800(reinterpret_cast<Target_0000000140C373F0*>(prompt));return;}type=type->parent;}}}





