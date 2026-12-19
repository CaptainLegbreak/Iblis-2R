// Non-original composed copy-assignment view: six scalars, two actual vector boundaries, observed trailing fields.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Entry_140087440{char data[0xe0];};
void sub_0000000140087440(Entry_140087440*,Entry_140087440*); // 0x0000000140087440
struct SmallVector_1402670A0{void* data;unsigned long long count;long long capacity;SmallVector_1402670A0& operator=(const SmallVector_1402670A0&);};
struct SmallVector_1402C8380{Entry_140087440* data;unsigned long long count;long long capacity;SmallVector_1402C8380& operator=(const SmallVector_1402C8380&);};
void sub_00000001402670A0(SmallVector_1402670A0*,const SmallVector_1402670A0*); // 0x00000001402670A0
void sub_00000001402C8380(SmallVector_1402C8380*,const SmallVector_1402C8380*); // 0x00000001402C8380
inline SmallVector_1402670A0& SmallVector_1402670A0::operator=(const SmallVector_1402670A0& other){if(this!=&other){if(capacity>=0){auto old=data;sub_0000000140BB4BD0()->Free(old);data=nullptr;}sub_00000001402670A0(this,&other);}return *this;}
inline SmallVector_1402C8380& SmallVector_1402C8380::operator=(const SmallVector_1402C8380& other){if(this!=&other){sub_0000000140087440(data,data+count);if(capacity>=0){auto old=data;sub_0000000140BB4BD0()->Free(old);data=nullptr;}sub_00000001402C8380(this,&other);}return *this;}
struct Value{int a,b,c,d,e,f;SmallVector_1402670A0 first;char gap30[0x28];SmallVector_1402C8380 second;char gap70[0x700];unsigned char flag;int tail1,tail2;Value& operator=(const Value&);};
// 0x0000000140334990
Value& Value::operator=(const Value& other){a=other.a;b=other.b;c=other.c;d=other.d;e=other.e;f=other.f;first=other.first;second=other.second;flag=other.flag;tail1=other.tail1;tail2=other.tail2;return *this;}
