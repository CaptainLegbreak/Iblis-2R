using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
inline void*operator new(U64,void*p)noexcept{return p;}
struct Allocator;struct AllocatorTable{void*slot0;void*(*Allocate)(Allocator*,U64,U64);};struct Allocator{AllocatorTable*table;};
// non-original physical Allocate slot view; canonical allocator accessor retained.
// Full D2LevelTxt.h67 record, with retail-only removal of the classic Expansion field
// independently corroborated by all current LvlPrest schema offsets and row428.
struct Record{int def,levelId,populate,logicals,outdoors,animate,killEdge,fillBlanks,animSpeed,sizeX,sizeY,autoMap,scan,pops,popPad,files;char file[6][60];unsigned dt1Mask;};
static_assert(sizeof(Record)==428,"current LvlPrest extent");
struct Array{Record*data;U64 size;U64 capacity;void sub_00000001402A4770(Array&);void Copy(const Record*,const Record*);};
// Start the actual POD lifetime before its complete memberwise assignment; no uninitialized object access.
inline void Construct(const Record*first,const Record*last,Record*out){for(;first!=last;++first,++out){new(out)Record;*out=*first;}}
inline void Array::Copy(const Record*first,const Record*last){auto count=last-first;if((U64)count>(this->capacity&0x7fffffffffffffffull)||(long long)this->capacity>=0){auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=allocator->table->Allocate;this->data=static_cast<Record*>(allocate(allocator,count*sizeof(Record),16));this->capacity=count&0x7fffffffffffffffull;}Construct(first,last,this->data);this->size=count;}
// 0x1402A4770
void Array::sub_00000001402A4770(Array&other){if((long long)other.capacity>=0){auto fresh=other.data;capacity&=0x7fffffffffffffffull;data=fresh;size=other.size;capacity=other.capacity&0x7fffffffffffffffull;other.data=nullptr;other.size=0;other.capacity&=0x8000000000000000ull;}else{size=0;Copy(other.data,other.data+other.size);}}
