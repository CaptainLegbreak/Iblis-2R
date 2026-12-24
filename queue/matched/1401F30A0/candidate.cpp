struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node {Node* next;void* data;char pad10[8];long long capacity;};
struct Element;struct InsertResult {void* node;void* bucket;void* end;bool inserted;};
struct Table {unsigned long long bucketCount;Node** buckets;unsigned long long count;
InsertResult Insert(const Element&); // 0x00000001401F3180
};
struct Element {char data[0x60];};
struct ElementRange {Element* first;Element* last;};
inline void DestroyNode(Node* p){if(p->capacity>=0){void* data=p->data;sub_0000000140B3AC60()->Free(data);}sub_0000000140B3AC60()->Free(p);}
inline void ClearTable(Table* self){if(self->buckets){for(unsigned long long i=0;i<self->bucketCount;++i){auto p=self->buckets[i];while(p){auto next=p->next;DestroyNode(p);p=next;}self->buckets[i]=nullptr;}}self->count=0;}
// Replaces a bucket table's contents from a stable copied input range.
// 0x00000001401F30A0
Table* sub_00000001401F30A0(Table* self,const ElementRange& input){/* non-original: explicit alignment records the retail snapshot SIMD alignment. */ alignas(16) ElementRange range=input;ClearTable(self);auto last=range.last;for(auto p=range.first;p!=last;++p)self->Insert(*p);return self;}
