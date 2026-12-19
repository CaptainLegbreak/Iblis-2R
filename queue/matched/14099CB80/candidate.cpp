using U64=unsigned long long;
struct Storage_1400781C0{U64 aWords[5];};
union Tagged14005F1C0{unsigned char bHeap:1;U64 nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Target_Callback{virtual void Destroy(int);};
struct Callback:Storage_1400781C0{void Reset(){auto target=(*reinterpret_cast<const unsigned char*>(this)&1)?reinterpret_cast<Target_Callback*>(aWords[0]&~1ull):reinterpret_cast<Target_Callback*>(this);if(target){target->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}~Callback(){Reset();}};
#include <emmintrin.h>
struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10*,int,void*); // 0x0000000140A15F10
// iblis: differs Uses actual Registry_140A15F10 parameter from its verified definition; prior void* declarations erase the same registry object at context+1070.
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc*); // 0x000000014098C480
// iblis: differs Uses actual sub_000000014098C480Strc pointer from its verified definition; prior void* declarations are opaque views of the same released resource.
struct Entry_99CB80{U64 first;void*payload;};
struct Handle_99CB80{sub_000000014098C480Strc*ptr;void Reset(){if(ptr)sub_000000014098C480(ptr);ptr=nullptr;}};struct Array_99CB80{Entry_99CB80*data;U64 size,capacity;void Clear(){size=0;}};
struct Owner_99CB80{char prefix[0x18];Handle_99CB80 resource;Array_99CB80 array;Callback first,second;void sub_000000014099CB80(void*context);};
// non-original whole16B value snapshot/projection matches observed MOVUPS,PSRLDQ,MOVQ; both actual entry fields are valid. Callbacks are reset without ending member lifetimes.
// 0x000000014099CB80
void Owner_99CB80::sub_000000014099CB80(void*context){for(auto entry=array.data,last=entry+array.size;entry!=last;++entry){auto value=_mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(entry)));auto payload=reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_srli_si128(value,8)));sub_0000000140A15F10(reinterpret_cast<Registry_140A15F10*>(static_cast<char*>(context)+0x1070),11,payload);}array.Clear();resource.Reset();first.Reset();second.Reset();}
