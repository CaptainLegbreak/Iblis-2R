struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer1402EAA90 { void* pData; long long nSize; long long nCapacity; };
void sub_00000001400E9180(Buffer1402EAA90*,const Buffer1402EAA90*); // 0x00000001400E9180
// iblis: differs This caller passes the source buffer in RDX and destination in RCX; the older one-argument declarations omit the observed copy input.
void sub_00000001402EAA90(Buffer1402EAA90*,Buffer1402EAA90*); // 0x00000001402EAA90
struct Array333C40 { Buffer1402EAA90* data; long long size; long long capacity; };
// Moves buffer elements into zero-initialized destination storage, then destroys and frees the source range.
// 0x00000001402EA870
void sub_00000001402EA870(Array333C40* a, Buffer1402EAA90* out) {
 auto end=a->data+a->size; for(auto p=a->data;p!=end;++out,++p) { out->pData=0;out->nSize=0;out->nCapacity=0;sub_00000001400E9180(out,p); }
 sub_00000001402EAA90(a->data,a->data+a->size);
 if(a->capacity>=0) { auto data=a->data;sub_0000000140B3AC60()->Free(data);a->data=0; }
}


