using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
struct BlzIntHashNode;
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};
void sub_0000000140097090_Rehash(BlzIntHashTable*,U64); // 0x0000000140097090

struct Pair_140C35540{int nKey;int nPad;U64 nValue;};
struct Node_140C35540{Node_140C35540*pNext;Pair_140C35540 tValue;};
struct Range_140C35540{const Pair_140C35540*pBegin;const Pair_140C35540*pEnd;};

inline U64 Hash(long long key){U64 h=key;h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
inline Node_140C35540** Find(Node_140C35540**link,int key){while(auto node=*link){if(key==node->tValue.nKey)break;link=&node->pNext;}return link;}

// 0x0000000140C35540
BlzIntHashTable* sub_0000000140C35540(BlzIntHashTable*self,const Range_140C35540*range)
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
        if(!self->ppBuckets)sub_0000000140097090_Rehash(self,self->nBucketCount);
        auto link=Find(reinterpret_cast<Node_140C35540**>(&self->ppBuckets[h&(self->nBucketCount-1)]),it->nKey);
        if(!*link)
        {
            auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
            auto allocate=allocator->table->allocate;
            auto node=static_cast<Node_140C35540*>(allocate(allocator,0x18,0x10));
            node->pNext=nullptr;
            node->tValue=*it;
            *link=node;
            ++self->nSize;
            if((float)self->nSize/(float)self->nBucketCount>self->fMaxLoadFactor)sub_0000000140097090_Rehash(self,self->nBucketCount*2);
        }
    }
    return self;
}
