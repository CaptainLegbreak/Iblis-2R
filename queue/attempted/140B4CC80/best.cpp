#include <string.h>
inline void CopyRange_140B4CC80(char* dest,unsigned long long capacity,const char* src,unsigned long long length) {
 if(capacity){unsigned long long copy=capacity-1;if(length<copy)copy=length;memcpy(dest,src,copy);dest[copy]=0;}
}
// Copies a bounded base name and appends a dot plus extension when space permits.
// 0x0000000140B4CC80
void sub_0000000140B4CC80(char* dest,unsigned long long capacity,const char* src,unsigned long long limit,const char* extension) {
 while(extension && *extension=='.')++extension;
 const char* end=src+limit;const char* stop=src;while(stop<end && *stop)++stop;
 unsigned long long length=stop-src;CopyRange_140B4CC80(dest,capacity,src,length);
 if(*extension && capacity>length+2){dest[length]='.';unsigned long long used=length+1;char* suffixDest=dest+used;capacity-=used;unsigned long long suffixLength=strlen(extension);if(capacity){--capacity;if(suffixLength<capacity)capacity=suffixLength;memcpy(suffixDest,extension,capacity);suffixDest[capacity]=0;}}
}
