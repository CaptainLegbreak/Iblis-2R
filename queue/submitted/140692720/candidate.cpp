struct Type{char prefix[0x10];Type* parent;};
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
Type* sub_0000000140675C90(); // 0x0000000140675C90
// iblis: differs actual returned type descriptor pointer, legacy void() placeholder.
struct Target_0000000140CB3B10;
void sub_00000001406770C0(Target_0000000140CB3B10*); // 0x00000001406770C0
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
// iblis: differs the verified tree has it as the string's assignment operator; this unit only passes the storage
struct VTable{void* slots[11];Type*(*GetType)(Widget*);};
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
inline unsigned long long Length_140692720(const char* sz)
{
    return *sz ? strlen(sz) : 0;
}
// 0x0000000140692720
void sub_0000000140692720(Widget* owner,const char* text){auto prompt=UI_FindDescendantByName(owner,"Prompt");if(prompt){auto target=sub_0000000140675C90();auto type=reinterpret_cast<VTable*>(prompt->virtualTable)->GetType(prompt);while(type){if(type==target){sub_0000000140069E00(reinterpret_cast<char*>(prompt)+0x88,text,Length_140692720(text));sub_00000001406770C0(reinterpret_cast<Target_0000000140CB3B10*>(prompt));return;}type=type->parent;}}}





