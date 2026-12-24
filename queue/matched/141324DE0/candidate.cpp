// non-original: volatile scalar bookkeeping view preserves each observed zero/count store and final active-byte store; actual original synchronization types remain unidentified.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct String_1400357E0 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_1400357E0(const char* text,unsigned long long length){sub_000000014005CDB0(this,text,length);}};
struct Slice_141324DE0 {const char* text;unsigned long long length;};
struct Group_141324DE0 {volatile unsigned long long count,a,b,c,d;__forceinline Group_141324DE0():a(0),b(0),c(0),d(0){count=1;}};
struct Owner_141324DE0 {unsigned first,second;String_1400357E0 name;Group_141324DE0 group0,group1,group2,group3,group4,group5;volatile bool active;Owner_141324DE0(unsigned,unsigned,const Slice_141324DE0*);};
// Constructs a named owner and initializes its six bookkeeping groups.
// 0x0000000141324DE0
Owner_141324DE0::Owner_141324DE0(unsigned a,unsigned b,const Slice_141324DE0* text):first(a),second(b),name(text->text,text->length),active(false){}
