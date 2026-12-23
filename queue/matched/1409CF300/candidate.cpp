#include <intrin.h>
struct Buffer_1409ABCE0{void** pData;unsigned long long nSize,nCapacity;};
struct Object_1409B28A0:Buffer_1409ABCE0{void* aInline[15];Object_1409B28A0(const Object_1409B28A0&); // 0x00000001409B28A0
};
struct Shared{void* vptr;volatile long refs;};
struct Retained{Shared* p;Retained(const Retained& s):p(s.p){if(p)_InterlockedIncrement(&p->refs);}};
struct Record{unsigned long long word;char child[0x128];};
struct Options{Record* data;long long count;unsigned long long capacity;bool enabled;char gap19[7];unsigned kind;Options(const Options&); // 0x00000001409B3690
};
struct Object_1409B1CF0
{
    ~Object_1409B1CF0();   // 0x00000001409B1CF0
};
struct Snapshot{void* owner;Object_1409B28A0 values;Retained held;Options options;~Snapshot(){((Object_1409B1CF0*)this)->~Object_1409B1CF0();}
};
struct Owner{void* vptr;Snapshot state;};
void sub_00000001409AB2F0(void*,const char*,Object_1409B28A0*,Options*); // 0x00000001409AB2F0
// Inferred composite snapshot source. Options aligned extent28 is grounded by complete9B3690 output fields through20, not cookie-derived padding.
// 0x00000001409CF300
bool sub_00000001409CF300(const Owner* self){Snapshot copy=self->state;sub_00000001409AB2F0(copy.owner,"PopcornBillboard",&copy.values,&copy.options);return true;}



