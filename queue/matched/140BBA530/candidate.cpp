using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
struct BlzIntHashNode;
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};
void sub_0000000140086A40_Rehash(BlzIntHashTable*,U64); // 0x0000000140086A40

struct Pair_140BBA530{int nKey;int nPad;U64 nValue;};
struct Node_140BBA530{Node_140BBA530*pNext;Pair_140BBA530 tValue;};
struct Range_140BBA530{const Pair_140BBA530*pBegin;const Pair_140BBA530*pEnd;};

inline U64 Hash(long long key){U64 h=key;h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
inline Node_140BBA530** Find(Node_140BBA530**link,int key){while(auto node=*link){if(key==node->tValue.nKey)break;link=&node->pNext;}return link;}

// 0x0000000140BBA530
BlzIntHashTable* sub_0000000140BBA530(BlzIntHashTable*self,const Range_140BBA530*range)
{
    auto end=range->pEnd;
    auto it=range->pBegin;
    self->nBucketCount=8;
    self->nSize=0;
    self->ppBuckets=nullptr;
    self->fMaxLoadFactor=1.0f;
    for(;it!=end;++it)
    {
        U64 h=Hash(it->nKey);
        if(!self->ppBuckets)sub_0000000140086A40_Rehash(self,self->nBucketCount);
        auto link=Find(reinterpret_cast<Node_140BBA530**>(&self->ppBuckets[h&(self->nBucketCount-1)]),it->nKey);
        if(!*link)
        {
            auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());
            auto allocate=allocator->table->allocate;
            auto node=static_cast<Node_140BBA530*>(allocate(allocator,0x18,0x10));
            node->pNext=nullptr;
            node->tValue=*it;
            *link=node;
            ++self->nSize;
            if((float)self->nSize/(float)self->nBucketCount>self->fMaxLoadFactor)sub_0000000140086A40_Rehash(self,self->nBucketCount*2);
        }
    }
    return self;
}
