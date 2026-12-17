struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer140333E60 { void* pData; long long nSize; long long nCapacity; };
void sub_0000000140105830(Buffer140333E60*,const Buffer140333E60*); // 0x0000000140105830
// iblis: differs This caller passes the source buffer in RDX and destination in RCX; the older one-argument declarations omit the observed copy input.
void sub_0000000140333E60(Buffer140333E60*,Buffer140333E60*); // 0x0000000140333E60
struct Array333C40 { Buffer140333E60* data; long long size; long long capacity; };
// Moves buffer elements into zero-initialized destination storage, then destroys and frees the source range.
// 0x0000000140333C40
void sub_0000000140333C40(Array333C40* a, Buffer140333E60* out) {
 auto end=a->data+a->size; for(auto p=a->data;p!=end;++out,++p) { out->pData=0;out->nSize=0;out->nCapacity=0;sub_0000000140105830(out,p); }
 sub_0000000140333E60(a->data,a->data+a->size);
 if(a->capacity>=0) { auto data=a->data;sub_0000000140BB4BD0()->Free(data);a->data=0; }
}


