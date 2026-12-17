using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct EngineAllocator{virtual void S0();virtual void*Allocate(U64,U64);virtual void S2();virtual void S3();virtual void Free(void*);};
// non-original: actual allocator virtual-slot ABI view retains canonical accessor declaration.
#include <new>
struct Array_1401048D0{char*pData;U64 nCount;U64 nCapacity:63;U64 bNotOwned:1;};
void*sub_00000001401048D0(Array_1401048D0*,U64); // 0x00000001401048D0
inline char* Copy(char*first,char*last,char*out){for(;first!=last;++first,++out)new(out)char(*first);return out;}
inline char* Backward(char*first,char*last,char*out){while(first!=last)*--out=*--last;return out;}
struct Gap{char*first,*middle,*last;};
struct Array:Array_1401048D0{Gap sub_0000000140105660(char*,U64);};
// 0x0000000140105660
Gap Array::sub_0000000140105660(char*position,U64 count){U64 oldSize=nCount;auto data=pData;auto index=position-data;nCount=oldSize+count;if(nCount<=nCapacity){auto end=data+oldSize;if(index+count<oldSize){Copy(end-count,end,end);Backward(position,pData+oldSize-count,pData+oldSize);auto finish=position+count;return{position,finish,finish};}else{Copy(position,end,data+index+count);return{position,pData+oldSize,pData+index+count};}}else{auto fresh=static_cast<char*>(sub_00000001401048D0(this,nCount));auto start=Copy(pData,position,fresh);auto finish=start+count;Copy(position,pData+oldSize,finish);if(!bNotOwned){auto old=pData;reinterpret_cast<EngineAllocator*>(sub_0000000140BB4BD0())->Free(old);}pData=fresh;bNotOwned=0;return{start,start,finish};}}
