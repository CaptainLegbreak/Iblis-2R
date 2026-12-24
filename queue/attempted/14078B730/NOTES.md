
## 2r-lanes0406-esk (esk), 2026-12-16 23:04:25

Reference-counted UTF16 blob constructor181 B. First real stdatomic store/fetch_add216 (reloads length after atomicstore, XADD); placement atomic constructor/operator++206. Native uses plain atomic initialization stores and ignored-return InterlockedIncrement LOCKINC. Explicit volatile long+InterlockedIncrement210; captured known-written length removes memory reload and width64 doubled offset206; positive-default Data selection204. Actual member constructor same204; int flag-length+u32 doubled206, reverted. Corrected length*2 arithmetic preserves distinct modulo32 allocation rounding and widened memcpy byte count; no unproven truncation. Native current source/body differ primarily16 B save/restore layout (native homesRBX20+5pushes versus ours3homes+3pushes), initial doubled LEA temporary and allocation LEAwidth, and conditional byte-pointer setup. Exact caller/callee4th retry input omission is labelled ABI adaptation: verified7E2F70 overwrites retry before read, keeping canonical declaration behind explicit3-arg call cast. No EQUAL or original-type claim. All bit widths/tail16zero/optional sourcecopy/refcount effects match observed logic.

Compatibility: original image guarded runnerSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded, no flag edits or game execution.

```cpp
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
struct Retry_140771E50 {bool bRetry;unsigned char aPad[3];};
void* sub_0000000140771E50(unsigned long long,unsigned,int,Retry_140771E50); // 0x0000000140771E50
using Allocate_14078B730=void*(*)(unsigned long long,unsigned,int);
extern Allocate_14078B730 g_0000000141CF8060; // 0x0000000141CF8060
extern const char g_0000000141669620[]; // 0x0000000141669620
// Non-original explicit reference-counted UTF-16 storage layout and vtable view.
struct Header_14078B730 {const void* table;volatile long references;unsigned zero;unsigned length;unsigned padding;wchar_t* external;};
struct Handle_14078B730 {Header_14078B730* value;Handle_14078B730(const wchar_t*,unsigned);};
// Non-original fallback ABI cast drops the verified callee's overwritten, unread retry input.
// Constructs a reference-counted UTF-16 buffer with zeroed tail padding.
// 0x000000014078B730
Handle_14078B730::Handle_14078B730(const wchar_t* source,unsigned length){auto p=this;if(length){unsigned long long doubled=(unsigned)(length*2);unsigned long long bytes=((doubled+17u)&0xfffffff0ull)+32ull;auto allocate=g_0000000141CF8060;auto header=(Header_14078B730*)(allocate?allocate(bytes,16,0):reinterpret_cast<Allocate_14078B730>(sub_0000000140771E50)(bytes,16,0));if(header){header->references=0;header->zero=0;header->length=length;header->table=g_0000000141669620;/* non-original captured metadata view: length was just published above */ auto data=(wchar_t*)(header+1);if((int)length<0)data=header->external;_mm_storeu_ps((float*)((char*)data+(doubled&0xfffffff0ull)),_mm_setzero_ps());if(source)memcpy(data,source,(unsigned long long)length*2);p->value=header;_InterlockedIncrement(&header->references);return;}}p->value=nullptr;return;}

```
