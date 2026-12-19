// Non-original minimal copy-assignment record; shared24-byte array and40-byte string boundaries, naturally unaligned24-byte bounds aggregate.
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array;
void sub_00000001401EBDB0(Array*,const Array*); // 0x00000001401EBDB0
// iblis: differs same24-byte SmallVector_14059E590 ABI, copy-source view const.
struct Array{void* data;unsigned long long count,capacity;Array& operator=(const Array& other){if(this!=&other){if((long long)capacity>=0){auto memory=data;auto a=sub_0000000140BB4BD0();a->Free(memory);data=nullptr;}sub_00000001401EBDB0(this,&other);}return *this;}};
struct String{char* data;unsigned long long count,capacity;char buffer[16];String& operator=(const String&); // 0x000000014008B000
};struct Bounds{float x,y,width,height;double extra;};struct Owner{void* unit;int a,b,c,d,e,f,g,h,i,j;Array stats;Bounds bounds;int field60;unsigned long long f68,f70,f78;String first,second;Owner& operator=(const Owner&);};
// 0x0000000140253680
Owner& Owner::operator=(const Owner& other){unit=other.unit;a=other.a;b=other.b;c=other.c;d=other.d;e=other.e;f=other.f;g=other.g;h=other.h;i=other.i;j=other.j;stats=other.stats;bounds=other.bounds;field60=other.field60;f68=other.f68;f70=other.f70;f78=other.f78;first=other.first;second=other.second;return *this;}
