#include <intrin.h>
#include <new>
#include <atomic>
#include <string.h>
#include <xmmintrin.h>
struct Retry_140771E50 {bool bRetry;unsigned char aPad[3];};
void* sub_0000000140771E50(unsigned long long,unsigned,int,Retry_140771E50); // 0x0000000140771E50
using Allocate_14078B730=void*(*)(unsigned long long,unsigned,int);
extern Allocate_14078B730 g_0000000141CF8060; // 0x0000000141CF8060
extern const char g_0000000141669620[]; // 0x0000000141669620
// Non-original explicit reference-counted UTF-16 storage layout and vtable view.
struct Header_14078B730 {const void* table;volatile long references;unsigned zero;unsigned length;unsigned padding;wchar_t* external;wchar_t* Data(){return (int)length<0?external:(wchar_t*)(this+1);}};
struct Handle_14078B730 {Header_14078B730* value;Handle_14078B730(const wchar_t*,unsigned);};
// Non-original fallback ABI cast drops the verified callee's overwritten, unread retry input.
// Constructs a reference-counted UTF-16 buffer with zeroed tail padding.
// 0x000000014078B730
Handle_14078B730::Handle_14078B730(const wchar_t* source,unsigned length){auto p=this;if(length){unsigned long long doubled=(unsigned)(length*2);unsigned long long bytes=((doubled+17u)&0xfffffff0ull)+32ull;auto allocate=g_0000000141CF8060;auto header=(Header_14078B730*)(allocate?allocate(bytes,16,0):reinterpret_cast<Allocate_14078B730>(sub_0000000140771E50)(bytes,16,0));if(header){header->references=0;header->zero=0;header->length=length;header->table=g_0000000141669620;/* non-original captured metadata view: length was just published above */ auto data=(wchar_t*)(header+1);if((int)length<0)data=header->external;_mm_storeu_ps((float*)((char*)data+(doubled&0xfffffff0ull)),_mm_setzero_ps());if(source)memcpy(data,source,(unsigned long long)length*2);p->value=header;_InterlockedIncrement(&header->references);return;}}p->value=nullptr;return;}
