#include <string.h>
struct String_1400357E0 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct View_14061B040 {const char* text;unsigned long long size;};
struct Widget_14061B040 {char unknown[0x7e8];int count;};
// Non-original table prefix view and explicit low32 length equality preserve the observed comparison widths.
// Non-original affine end-address view: ((4*count+0xAB)+count)*8 equals0x558+40*count.
// Finds a matching string and returns its index, or the table's count.
// 0x000000014061B040
long long sub_000000014061B040(Widget_14061B040* p,const View_14061B040* q){auto begin=(String_1400357E0*)((char*)p+0x558);auto current=begin;long long index=(long long)p->count*4+0xab;index+=p->count;auto end=(String_1400357E0*)((char*)p+index*8);if(current!=end){auto text=q->text;auto other=q->size;for(;current!=end;++current){auto own=current->nSize;auto length=other>=own?own:other;if(!length||memcmp(current->pData,text,length)==0){if((unsigned)own==(unsigned)other)break;}}}return current-(String_1400357E0*)((char*)p+0x558);}
