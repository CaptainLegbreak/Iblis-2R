// Non-original minimal copy-assignment record; shared 24-byte array boundary, naturally unaligned24-byte bounds aggregate.
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Array;
void sub_00000001401A97E0(Array*,const Array*); // 0x00000001401A97E0
// iblis: differs same24-byte SmallVector_14052FC60 ABI, copy-source view const.
struct Array{void* data;unsigned long long count,capacity;Array& operator=(const Array& other){if(this!=&other){if((long long)capacity>=0){auto memory=data;auto a=sub_0000000140B3AC60();a->Free(memory);data=nullptr;}sub_00000001401A97E0(this,&other);}return *this;}};
struct Bounds{float x,y,width,height;double extra;};struct Owner{void* unit;int a,b,c,d,e,f,g,h,i,j;Array stats;Bounds bounds;int field60;unsigned long long f68,f70,f78;unsigned long long f80,f88;Owner& operator=(const Owner&);};
// 0x000000014020D930
Owner& Owner::operator=(const Owner& other){unit=other.unit;a=other.a;b=other.b;c=other.c;d=other.d;e=other.e;f=other.f;g=other.g;h=other.h;i=other.i;j=other.j;stats=other.stats;bounds=other.bounds;field60=other.field60;f68=other.f68;f70=other.f70;f78=other.f78;f80=other.f80;f88=other.f88;return *this;}
