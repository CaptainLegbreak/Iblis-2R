
## 2r-lanes0406-esk (esk), 2026-12-16 21:02:25

Original-image compatibility: guarded runner uses authenticated original88ea, recovered and absent ranges excluded. Fresh source reconstruction; reviewed full brief.

Five source variants, one distinct247 B body vs234 B target: unsigned and signed size intermediates, separate increment, child-size helper, staged child temporary. Compiler consistently folds tag1 into varint arms yielding constants2..6, original arms1..5 then separate tag. No original class identity proved. Do not infer middleware solely from varint format. Actual source or different grounded serializer helper IR needed; no padding/asm/flag changes.
```cpp
inline int VarintSize_1413F6E80(int n){if((unsigned)n<0x80)return 1;if((unsigned)n<0x4000)return 2;if((unsigned)n<0x200000)return 3;if((unsigned)n<0x10000000)return 4;return 5;}
struct Text_1413F6E80 {void* data;int length;};
inline unsigned TextSize_1413F6E80(Text_1413F6E80* p){return p->length+VarintSize_1413F6E80(p->length);}
struct Message_1413F6E80 {char pad0[0x10];unsigned unknownSize;char gap14[0x1C];unsigned flags,cachedSize;Text_1413F6E80* first;Text_1413F6E80* second;};
// Calculates and caches the encoded size of two optional length-delimited fields.
// 0x00000001413F6E80
unsigned sub_00000001413F6E80(Message_1413F6E80* p){int size=0;unsigned bits=p->flags;if((unsigned char)bits){if(bits&1){const int child=TextSize_1413F6E80(p->first);++size;size+=child;}bits>>=1;if(bits&1){const int child=TextSize_1413F6E80(p->second);++size;size+=child;}}size+=p->unknownSize;p->cachedSize=size;return size+VarintSize_1413F6E80(size);}

```
