// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Array_140940890{unsigned long long*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;unsigned long long storage[0x10];const unsigned long long*End()const{return data+size;}};
// Non-original inferred inline array and explicit allocator ABI view. Byte extent is shifted then arithmetically divided as native, without inventing wide-count bounds.
// 0x0000000140940890
Array_140940890*sub_0000000140940890(Array_140940890*p,const Array_140940890*source){p->size=0;p->data=p->storage;p->capacity=0x10;p->notOwned=1;auto begin=source->data;unsigned long long bytes=source->size*8;auto end=source->End();long long count=(long long)bytes>>3;if(count){auto data=p->storage;if((unsigned long long)count>0x10){unsigned long long size=(unsigned long long)count*8;data=(unsigned long long*)sub_0000000140B3AC60()->Allocate(size,0x8);p->data=data;p->notOwned=0;p->capacity=count;}auto out=data;for(auto it=begin;it!=end;++it,++out)*out=*it;p->size=count;}return p;}
