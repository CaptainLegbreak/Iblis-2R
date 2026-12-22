extern void**g_0000000141D0CEA0; // 0x0000000141D0CEA0
using Allocate_8B5800=void*(*)(void*,unsigned long long,unsigned long long);
struct Array_140919390{unsigned long long*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;unsigned long long storage[4];const unsigned long long*End()const{return data+size;}};
// Non-original inferred inline array and explicit allocator ABI view. Byte extent is shifted then arithmetically divided as native, without inventing wide-count bounds.
// 0x0000000140919390
Array_140919390*sub_0000000140919390(Array_140919390*p,const Array_140919390*source){p->size=0;p->data=p->storage;p->capacity=4;p->notOwned=1;auto begin=source->data;unsigned long long bytes=source->size*8;auto end=source->End();long long count=(long long)bytes>>3;if(count){auto data=p->storage;if((unsigned long long)count>4){unsigned long long size=(unsigned long long)count*8;if(!size)data=nullptr;else data=(unsigned long long*)((Allocate_8B5800)g_0000000141D0CEA0[1])(&g_0000000141D0CEA0,size,4);p->data=data;p->notOwned=0;p->capacity=count;}auto out=data;for(auto it=begin;it!=end;++it,++out)*out=*it;p->size=count;}return p;}
