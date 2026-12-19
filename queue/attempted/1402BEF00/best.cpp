// Ordinary TreasureClassEx parsed-row move constructor. Full current factory2B3170
// establishes uninitialized result24B and complete772B parsed rows; only allocator dependency.
using Size=unsigned long long;
inline void*operator new(Size,void*p)noexcept{return p;}
struct IAllocator_415AEB00;
struct AllocatorVtbl{void*slot0;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVtbl*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Row{char name[48];int picks;short group,level,quality[6];int noDrop;char items[10][64];int probability[10];short firstSeason,lastSeason;int questFlag,questFlagEx,condition;unsigned char noAlwaysSpawn;};
static_assert(sizeof(Row)==772,"actual current parsed row extent");
struct Array{Row*data;Size size;Size capacity:63;Size notOwned:1;Array(Array&&);
 __forceinline void CopyRange(Row*first,Row*end){Size count=end-first;auto allocator=sub_0000000140BB4BD0();auto destination=static_cast<Row*>(allocator->pVtbl->Alloc(allocator,count*sizeof(Row),16));data=destination;capacity=count;notOwned=0;for(Size i=0;i<count;++i)new(destination+i)Row;while(first!=end){*destination=*first;++destination;++first;}size=count;}};
// 0x00000001402BEF00
Array::Array(Array&&other):data(nullptr),size(0),capacity(0),notOwned(0){
 auto first=other.data;
 if(!other.notOwned){data=first;size=other.size;capacity=other.capacity;other.capacity=0;other.data=nullptr;other.size=0;}
 else{
  CopyRange(first,first+other.size);
 }
}

