// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00 {virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// non-original: physical virtual allocation slot absent from older erased allocator prototype.
struct Alloc_14023D3A0 {virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
using Word_14023D3A0=unsigned long long;
struct Gap_14023D3A0 {Word_14023D3A0* first;Word_14023D3A0* middle;Word_14023D3A0* last;};
struct Array_14023D3A0 {Word_14023D3A0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long borrowed:1;Gap_14023D3A0 Insert(Word_14023D3A0*);};
// 0x000000014023D3A0
Gap_14023D3A0 Array_14023D3A0::Insert(Word_14023D3A0* position){
 auto oldSize=size;auto index=position-data;auto next=oldSize+1;size=next;
 if(next<=capacity){auto end=data+oldSize;if((unsigned long long)(index+1)<oldSize){auto tail=data+oldSize-1;auto dest=end;for(auto p=tail;p!=end;++p,++dest)new(dest)Word_14023D3A0(*p);tail=data+oldSize-1;auto out=data+oldSize;while(tail!=position){--tail;--out;*out=*tail;}return{position,position+1,position+1};}
 auto dest=data+index+1;for(auto p=position;p!=end;++p,++dest)new(dest)Word_14023D3A0(*p);return{position,data+oldSize,data+index+1};}
 auto cap=capacity+(capacity>>1);if(cap<next)cap=next;capacity=cap;
 auto fresh=(Word_14023D3A0*)reinterpret_cast<Alloc_14023D3A0*>(sub_0000000140BB4BD0())->Allocate(cap*8,16);auto dest=fresh;for(auto p=data;p!=position;++p,++dest)new(dest)Word_14023D3A0(*p);auto after=dest+1;auto q=after;auto end=data+oldSize;for(auto p=position;p!=end;++p,++q)new(q)Word_14023D3A0(*p);
 if(!borrowed){auto p=data;sub_0000000140BB4BD0()->Free(p);}data=fresh;borrowed=0;return{dest,dest,after};
}
