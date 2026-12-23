// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <new>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"


// non-original observed bit-preserving member-copy view. Natural alignment gaps are deliberately left untouched; no extra storage is copied.
struct Record_57D790{unsigned char byte00;unsigned f04,f08,f0C,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34,f38,f3C,f40,f44,f48,f4C,f50,f54,f58;unsigned long long word60,word68;unsigned char byte70;unsigned f74;unsigned long long word78;unsigned char byte80;unsigned f84,f88,f8C,f90,f94,f98,f9C,fA0,fA4,fA8,fAC,fB0,fB4,fB8,fBC,fC0,fC4,fC8,fCC,fD0,fD4;
    __forceinline Record_57D790(const Record_57D790& tOther);
};
// 0x000000014057D790
static __declspec(noinline) Record_57D790*sub_000000014057D790(Record_57D790*self,const Record_57D790*other){
self->byte00=other->byte00;
self->f04=other->f04;
self->f08=other->f08;
self->f0C=other->f0C;
self->f10=other->f10;
self->f14=other->f14;
self->f18=other->f18;
self->f1C=other->f1C;
self->f20=other->f20;
self->f24=other->f24;
self->f28=other->f28;
self->f2C=other->f2C;
self->f30=other->f30;
self->f34=other->f34;
self->f38=other->f38;
self->f3C=other->f3C;
self->f40=other->f40;
self->f44=other->f44;
self->f48=other->f48;
self->f4C=other->f4C;
self->f50=other->f50;
self->f54=other->f54;
self->f58=other->f58;
self->word60=other->word60;
self->word68=other->word68;
self->byte70=other->byte70;
self->f74=other->f74;
self->word78=other->word78;
self->byte80=other->byte80;
self->f84=other->f84;
self->f88=other->f88;
self->f8C=other->f8C;
self->f90=other->f90;
self->f94=other->f94;
self->f98=other->f98;
self->f9C=other->f9C;
self->fA0=other->fA0;
self->fA4=other->fA4;
self->fA8=other->fA8;
self->fAC=other->fAC;
self->fB0=other->fB0;
self->fB4=other->fB4;
self->fB8=other->fB8;
self->fBC=other->fBC;
self->fC0=other->fC0;
self->fC4=other->fC4;
self->fC8=other->fC8;
self->fCC=other->fCC;
self->fD0=other->fD0;
self->fD4=other->fD4;
return self;}
__forceinline Record_57D790::Record_57D790(const Record_57D790& tOther) { sub_000000014057D790(this, &tOther); }

template<> template<> Record_57D790* std::vector<Record_57D790>::_Emplace_reallocate<Record_57D790>(Record_57D790* const pWhere, Record_57D790&& tValue);   // 0x00000001405C0570

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BD5D0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Record_57D790> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Record_57D790& tComponent)
    {
        // Room for the copy, which nothing destroys.
        union Room
        {
            Record_57D790 tValue;

            Room() {}
        } tRoom;
        tInstances.push_back(std::move(*sub_000000014057D790(&tRoom.tValue, &tComponent)));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14058F5A0;
struct Registry_14058F5A0
{
    Pool_14058F5A0& Assure();   // 0x000000014058F5A0
};

struct Entry_1405BD5D0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BD5D0
{
    void* pUnk00;                           // 0x00
    Registry_14058F5A0* pRegistry;          // 0x08
    Entry_1405BD5D0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BD5D0* End() const { return pEntries + nEntries; }
};

struct Span_1405BD5D0
{
    Entry_1405BD5D0* pData;
    unsigned long long nSize;
    Entry_1405BD5D0* begin() const { return pData; }
    Entry_1405BD5D0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BD5D0* Circular(Entry_1405BD5D0* pBegin, Entry_1405BD5D0* pEnd, Entry_1405BD5D0* pHint, int nKey, const Table_1405BD5D0* pTable)
{
    Entry_1405BD5D0* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_1405BD5D0
{
    Table_1405BD5D0* pTable;                // 0x00
    Entry_1405BD5D0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Record_57D790& tComponent) const
    {
        Table_1405BD5D0* p = pTable;
        const Span_1405BD5D0& t = reinterpret_cast<const Span_1405BD5D0&>(p->pEntries);
        Entry_1405BD5D0* const pHint = *ppHint;
        Entry_1405BD5D0* const pFirst = t.begin();
        Entry_1405BD5D0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14058F5A0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BD5D0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BD5D0
template void entt::basic_view<entt::entity, entt::exclude_t<>, Record_57D790>::each<Visit_1405BD5D0>(Visit_1405BD5D0) const;
