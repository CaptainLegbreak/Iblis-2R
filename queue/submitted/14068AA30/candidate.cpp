#include <string.h>
struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct View_14068AA30 {const char* text;unsigned long long size;};
struct Widget_14068AA30 {char unknown[0x7e8];int count;};
// Non-original table prefix view and explicit low32 length equality preserve the observed comparison widths.
// Non-original affine end-address view: ((4*count+0xAB)+count)*8 equals0x558+40*count.
// Finds a matching string and returns its index, or the table's count.
// 0x000000014068AA30
long long sub_000000014068AA30(Widget_14068AA30* p,const View_14068AA30* q){auto begin=(String_140035890*)((char*)p+0x558);auto current=begin;long long index=(long long)p->count*4+0xab;index+=p->count;auto end=(String_140035890*)((char*)p+index*8);if(current!=end){auto text=q->text;auto other=q->size;for(;current!=end;++current){auto own=current->nSize;auto length=other>=own?own:other;if(!length||memcmp(current->pData,text,length)==0){if((unsigned)own==(unsigned)other)break;}}}return current-(String_140035890*)((char*)p+0x558);}
