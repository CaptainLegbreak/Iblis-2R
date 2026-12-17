
## 2r-lanes0406-esk (esk), 2026-12-16 20:44:24

Original-image compatibility: every operation uses the guarded runner with the authenticated original88ea image; missing/recovered ranges are excluded.

Bounded 12-compile source review: baseline void inline bounded copy 226/230 B; capacity-mutating helper 221 B. Returned count/end variants identical to baseline; null-first store differs semantically for overlap and was discarded. Separate suffix destination produced 230 B but relocation offset mismatch, not a byte match. Mixed first-copy local count and second mutable-capacity copy was 224 B; moving suffix pointer assignment before capacity subtraction gave 229 B. Target retains first copy temporary through the common epilogue, unlike these sources. No fabricated calls or guessed runtime behavior. Baseline source retained below for honest handoff.
```cpp
#include <string.h>
inline void CopyRange_140BC70F0(char* dest,unsigned long long capacity,const char* src,unsigned long long length) {
 if(capacity){unsigned long long copy=capacity-1;if(length<copy)copy=length;memcpy(dest,src,copy);dest[copy]=0;}
}
// Copies a bounded base name and appends a dot plus extension when space permits.
// 0x0000000140BC70F0
void sub_0000000140BC70F0(char* dest,unsigned long long capacity,const char* src,unsigned long long limit,const char* extension) {
 while(extension && *extension=='.')++extension;
 const char* end=src+limit;const char* stop=src;while(stop<end && *stop)++stop;
 unsigned long long length=stop-src;CopyRange_140BC70F0(dest,capacity,src,length);
 if(*extension && capacity>length+2){dest[length]='.';unsigned long long used=length+1;capacity-=used;dest+=used;CopyRange_140BC70F0(dest,capacity,extension,strlen(extension));}
}

```
