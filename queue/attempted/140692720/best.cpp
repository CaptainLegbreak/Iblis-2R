struct Type{char prefix[0x10];Type* parent;};
struct Widget{void* virtualTable;const char* name;unsigned char reserved[72];Widget** begin;unsigned long long count;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
Type* sub_0000000140675C90(); // 0x0000000140675C90
// iblis: differs actual returned type descriptor pointer, legacy void() placeholder.
struct Target_0000000140CB3B10;
void sub_00000001406770C0(Target_0000000140CB3B10*); // 0x00000001406770C0
void sub_0000000140069E00(void*,const char*,unsigned long long); // 0x0000000140069E00
struct VTable{void* slots[11];Type*(*GetType)(Widget*);};
// non-original: byte-view accessor expresses the observed indexed string walk.
struct ByteView{const char* data;char operator[](unsigned long long n)const{return data[n];}};
inline unsigned long long Length(const char* p){ByteView view{p};if(*p){long long n=-1;do{++n;}while(view[n]);return n;}return 0;}
// 0x0000000140692720
void sub_0000000140692720(Widget* owner,const char* text){auto prompt=UI_FindDescendantByName(owner,"Prompt");if(prompt){auto target=sub_0000000140675C90();auto type=reinterpret_cast<VTable*>(prompt->virtualTable)->GetType(prompt);while(type){if(type==target){sub_0000000140069E00(reinterpret_cast<char*>(prompt)+0x88,text,Length(text));sub_00000001406770C0(reinterpret_cast<Target_0000000140CB3B10*>(prompt));return;}type=type->parent;}}}





