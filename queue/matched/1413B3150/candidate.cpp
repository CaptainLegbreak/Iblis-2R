// non-original: volatile scalar bookkeeping view preserves each observed zero/count store and final active-byte store; actual original synchronization types remain unidentified.
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890(const char* text,unsigned long long length){sub_000000014005CDA0(this,text,length);}};
struct Slice_1413B3150 {const char* text;unsigned long long length;};
struct Group_1413B3150 {volatile unsigned long long count,a,b,c,d;__forceinline Group_1413B3150():a(0),b(0),c(0),d(0){count=1;}};
struct Owner_1413B3150 {unsigned first,second;String_140035890 name;Group_1413B3150 group0,group1,group2,group3,group4,group5;volatile bool active;Owner_1413B3150(unsigned,unsigned,const Slice_1413B3150*);};
// Constructs a named owner and initializes its six bookkeeping groups.
// 0x00000001413B3150
Owner_1413B3150::Owner_1413B3150(unsigned a,unsigned b,const Slice_1413B3150* text):first(a),second(b),name(text->text,text->length),active(false){}
