
## 2r-lanes0406-esk (esk), 2026-12-16 23:15:01

Nested string suffix copy195 B. Simple mutating-view selfcopy eliminated152 B. Fresh named view values returned as const lvalues restore snapshots201 B; explicit nullable branch and unsigned skipped-length delta restore195 B/79 differences. Native scalar data/length tempsRCX/EAX and MOVAPS load/MOVDQA store; ours data/length temps differ and integer copies chooseMOVDQAload. Float copy ctor191 B, tagged Blob metadata getter205; explicit __m128 value getter201 then typed integer union+Data getter191; reversed argument constructor+Length getter202. All grounded interface/lifetime variants, no arbitrary opcode identities tested. Observed low30 length/high external flag, nested offsets38/188/48/10, positive clamp63, tail bytes exact. Inferred vector interface and const-lvalue return labelled non-original. No exact; representation padding is opaque, untouched and not consumed semantically beyond value copies. Need actual view getter/copy class ABI, no more inert spelling.

Compatibility: mandatory guarded original-imageSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c;105 recovered pages excluded. No compiler flags/tool edits/game execution.

```cpp
#include <emmintrin.h>
#include <string.h>
// Non-original mixed SIMD value-copy view reflects observed pointer/length snapshots.
struct __declspec(align(16)) View_140F618C0 {union {struct {const char* data;unsigned length,padding;};__m128 packed;};View_140F618C0()=default;View_140F618C0(const View_140F618C0& rhs){_mm_store_si128((__m128i*)this,_mm_castps_si128(rhs.packed));}View_140F618C0& operator=(const View_140F618C0& rhs){_mm_store_si128((__m128i*)this,_mm_castps_si128(rhs.packed));return *this;}static View_140F618C0 Set(const char* p,unsigned n){View_140F618C0 result;result.data=p;result.length=n;return static_cast<const View_140F618C0&>(result);}View_140F618C0 Suffix(unsigned n)const{unsigned skipped=length-n;return Set(data+skipped,n);}};
struct InitialView_140F618C0 {const char* data;unsigned length,padding;};
extern const InitialView_140F618C0 g_0000000141716FB0; // 0x0000000141716FB0
struct Blob_140F618C0 {char unknown[16];unsigned length;char unknown14[12];union {const char* external;char text[8];};};
struct Level3_140F618C0 {char unknown[16];Blob_140F618C0* blob;};
struct Level2_140F618C0 {char unknown[72];Level3_140F618C0* next;};
struct Level1_140F618C0 {char unknown[0x188];Level2_140F618C0* next;};
struct Input_140F618C0 {char unknown[56];Level1_140F618C0* next;};
// Copies the last63 bytes of a nullable nested string into a terminated output buffer.
// 0x0000000140F618C0
char* sub_0000000140F618C0(char* output,Input_140F618C0* input){View_140F618C0 view;view.packed=_mm_loadu_ps((const float*)&g_0000000141716FB0);if(input&&input->next&&input->next->next&&input->next->next->next){auto blob=input->next->next->next->blob;const char* data=nullptr;unsigned length=0;if(blob){data=blob->text;if((int)blob->length<0)data=blob->external;length=blob->length&0x3fffffff;view=view.Set(data,length);}else view=view.Set(nullptr,0);}if(view.length>63)view=view.Suffix(63);memcpy(output,view.data,view.length);output[view.length]=0;return output;}

```
