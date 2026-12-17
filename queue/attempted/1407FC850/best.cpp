#include <intrin.h>
#include <new>
#include <atomic>
#include <string.h>
#include <xmmintrin.h>
struct Retry_1407E2F70 {bool bRetry;unsigned char aPad[3];};
void* sub_00000001407E2F70(unsigned long long,unsigned,int,Retry_1407E2F70); // 0x00000001407E2F70
using Allocate_1407FC850=void*(*)(unsigned long long,unsigned,int);
extern Allocate_1407FC850 g_0000000141DE7268; // 0x0000000141DE7268
extern const char g_0000000141756748[]; // 0x0000000141756748
// Non-original explicit reference-counted UTF-16 storage layout and vtable view.
struct Header_1407FC850 {const void* table;volatile long references;unsigned zero;unsigned length;unsigned padding;wchar_t* external;wchar_t* Data(){return (int)length<0?external:(wchar_t*)(this+1);}};
struct Handle_1407FC850 {Header_1407FC850* value;Handle_1407FC850(const wchar_t*,unsigned);};
// Non-original fallback ABI cast drops the verified callee's overwritten, unread retry input.
// Constructs a reference-counted UTF-16 buffer with zeroed tail padding.
// 0x00000001407FC850
Handle_1407FC850::Handle_1407FC850(const wchar_t* source,unsigned length){auto p=this;if(length){unsigned long long doubled=(unsigned)(length*2);unsigned long long bytes=((doubled+17u)&0xfffffff0ull)+32ull;auto allocate=g_0000000141DE7268;auto header=(Header_1407FC850*)(allocate?allocate(bytes,16,0):reinterpret_cast<Allocate_1407FC850>(sub_00000001407E2F70)(bytes,16,0));if(header){header->references=0;header->zero=0;header->length=length;header->table=g_0000000141756748;/* non-original captured metadata view: length was just published above */ auto data=(wchar_t*)(header+1);if((int)length<0)data=header->external;_mm_storeu_ps((float*)((char*)data+(doubled&0xfffffff0ull)),_mm_setzero_ps());if(source)memcpy(data,source,(unsigned long long)length*2);p->value=header;_InterlockedIncrement(&header->references);return;}}p->value=nullptr;return;}
