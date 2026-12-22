#include <cstddef>
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140953530)(void* pMemory, int nFlags);
extern Free_0000000140953530 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_0000000140953530
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_0000000140953530
{
    RefObject_0000000140953530* p;
    RefPtr_0000000140953530(RefObject_0000000140953530* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    RefPtr_0000000140953530(const RefPtr_0000000140953530& other) : p(other.p)
    {
        if (p)
            ++*(std::atomic<int>*)&p->nRefCount;
    }
    ~RefPtr_0000000140953530()
    {
        if (p && (*(std::atomic<int>*)&p->nRefCount)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

void sub_0000000140F05150(RefObject_0000000140953530* pObject, bool bValue);   // 0x0000000140F05150

struct Owner_0000000140953530
{
    char pad00[0x18];
    RefPtr_0000000140953530 pObject;       // 0x18
    char pad20[0x14];
    bool bValue;                           // 0x34
};

inline void SetValue_0000000140953530(Owner_0000000140953530* pThis, bool bValue)
{
    [&]() -> void
    {
        pThis->bValue = bValue;
        if (pThis->pObject.p)
        {
            RefPtr_0000000140953530 pObject(pThis->pObject);
            sub_0000000140F05150(pObject.p, pThis->bValue);
        }
    }();
}

struct Registry{char unknown[0x30];unsigned* first;unsigned* last;char gap[0x20];unsigned freeHead;};
struct Component{Owner_0000000140953530* object;char gap[0x18];unsigned state;char gap24[4];bool bAttached;};
struct Owner{char gap[0x18];unsigned entity;bool destroy;};
void* sub_00000001406DB100(); // 0x00000001406DB100
Component* sub_000000014054BB00(Registry*,unsigned); // 0x000000014054BB00
// iblis: differs the same registry lookup seen through this unit's minimal registry and component views (entity passed as its raw id)
void sub_00000001405339A0(void*,int); // 0x00000001405339A0
void sub_0000000140905830(Component*); // 0x0000000140905830
// iblis: differs the component as this unit's view of it
inline bool Valid(Registry* registry,unsigned entity){const std::size_t index=entity&0xfffff;auto first=registry->first;auto count=registry->last-first;return index<static_cast<std::size_t>(count)&&first[index]==entity;}
// Entity component teardown like 0x140611850, but a component still attached to its object only clears the
// object's flag (0x140953530 inlined) instead of destroying the entity.
// 0x0000000140613500
void sub_0000000140613500(Owner* self, void* pUnused){ // non-original: the unused second parameter keeps rcx's home slot free, as the image's rbx save at [rsp+0x10] shows
auto registry=static_cast<Registry*>(sub_00000001406DB100());unsigned entity=self->entity;unsigned index=entity&0xfffff;if(!Valid(registry,entity))return;auto component=sub_000000014054BB00(registry,entity);if(!component)return;if(self->destroy){component->state=0;if(component->bAttached){SetValue_0000000140953530(component->object,false);return;}entity=self->entity;sub_00000001405339A0(registry,entity);index=entity&0xfffff;registry->first[index]=((entity&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=index;return;}if(component->object)sub_0000000140905830(component);}
