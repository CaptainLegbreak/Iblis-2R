#include <intrin.h>
struct Buffer_140939090{void** pData;unsigned long long nSize,nCapacity;};
struct Object_14093FC50:Buffer_140939090{void* aInline[15];Object_14093FC50(const Object_14093FC50&); // 0x000000014093FC50
};
struct Shared{void* vptr;volatile long refs;};
struct Retained{Shared* p;Retained(const Retained& s):p(s.p){if(p)_InterlockedIncrement(&p->refs);}};
struct Record{unsigned long long word;char child[0x128];};
struct Options{Record* data;long long count;unsigned long long capacity;bool enabled;char gap19[7];unsigned kind;Options(const Options&); // 0x0000000140940A40
};
struct Object_14093F0A0
{
    ~Object_14093F0A0();   // 0x000000014093F0A0
};
struct Snapshot{void* owner;Object_14093FC50 values;Retained held;Options options;~Snapshot(){((Object_14093F0A0*)this)->~Object_14093F0A0();}
};
struct Owner{void* vptr;Snapshot state;};
void sub_00000001409386A0(void*,const char*,Object_14093FC50*,Options*); // 0x00000001409386A0
// Inferred composite snapshot source. Options aligned extent28 is grounded by complete9B3690 output fields through20, not cookie-derived padding.
// 0x000000014095C6F0
bool sub_000000014095C6F0(const Owner* self){Snapshot copy=self->state;sub_00000001409386A0(copy.owner,"PopcornBillboard",&copy.values,&copy.options);return true;}



