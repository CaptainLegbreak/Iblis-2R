// Non-original composed copy-assignment view: six scalars, two actual vector boundaries, observed trailing fields.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Entry_140078610{char data[0xe0];};
void sub_0000000140078610(Entry_140078610*,Entry_140078610*); // 0x0000000140078610
struct Array_1402201C0{void* data;unsigned long long count;long long capacity;Array_1402201C0& operator=(const Array_1402201C0&);};
struct Array_14027EEE0{Entry_140078610* data;unsigned long long count;long long capacity;Array_14027EEE0& operator=(const Array_14027EEE0&);};
void sub_00000001402201C0(Array_1402201C0* pThis, Array_1402201C0* pOther);   // 0x00000001402201C0
void sub_000000014027EEE0(Array_14027EEE0* pThis, Array_14027EEE0* pOther);   // 0x000000014027EEE0
inline Array_1402201C0& Array_1402201C0::operator=(const Array_1402201C0& other){if(this!=&other){if(capacity>=0){auto old=data;sub_0000000140B3AC60()->Free(old);data=nullptr;}sub_00000001402201C0(this, (Array_1402201C0*)&other);}return *this;}
inline Array_14027EEE0& Array_14027EEE0::operator=(const Array_14027EEE0& other){if(this!=&other){sub_0000000140078610(data,data+count);if(capacity>=0){auto old=data;sub_0000000140B3AC60()->Free(old);data=nullptr;}sub_000000014027EEE0(this, (Array_14027EEE0*)&other);}return *this;}
struct Value{int a,b,c,d,e,f;Array_1402201C0 first;char gap30[0x28];Array_14027EEE0 second;char gap70[0x700];unsigned char flag;int tail1,tail2;Value& operator=(const Value&);};
// 0x00000001402EB3E0
Value& Value::operator=(const Value& other){a=other.a;b=other.b;c=other.c;d=other.d;e=other.e;f=other.f;first=other.first;second=other.second;flag=other.flag;tail1=other.tail1;tail2=other.tail2;return *this;}
