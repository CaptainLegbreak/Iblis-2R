extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct Owner_00000001409534A0;
void sub_00000001409534A0(Owner_00000001409534A0* pThis, bool bOff);   // 0x00000001409534A0

// The component: the owner it switches.
struct Component_14054BB70
{
    Owner_00000001409534A0* pOwner;         // 0x00
    char pad08[0x30 - 0x08];
};

// A sparse slot: the packed index in the low 20 bits, 0xFFFFF when empty.
union Slot_14054BB70
{
    unsigned int nValue;
    struct
    {
        unsigned int nIndex : 20;
        unsigned int nVersion : 12;
    };
};

// entt::basic_storage<Component>: the sparse pages of 256 slots and the dense components.
struct Pool_140548960
{
    void* pVtbl;                            // 0x00
    Slot_14054BB70** ppPages;               // 0x08
    Slot_14054BB70** ppPagesEnd;            // 0x10
    char pad18[0x38 - 0x18];
    Component_14054BB70* pComponents;       // 0x38

    Component_14054BB70* TryGet(unsigned int nEntity)
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        if (nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage])
        {
            Slot_14054BB70& tSlot = ppPages[nPage][nEntity & 0xFF];
            if (tSlot.nIndex != 0xFFFFF)
                return &pComponents[tSlot.nValue];
        }
        return nullptr;
    }
};

struct Registry_140548960
{
    Pool_140548960& Assure();               // 0x0000000140548960
};
void* sub_00000001406DB100();   // 0x00000001406DB100

struct RefCount_14054BB70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// The entities to switch.
struct Entities_14054BB70
{
    char pad00[0x10];
    unsigned int* pEntities;                // 0x10
    unsigned long long nCount;              // 0x18
};

// std::shared_ptr<Entities>.
struct SharedEntities_14054BB70
{
    Entities_14054BB70* pObject;            // 0x00
    RefCount_14054BB70* pRep;               // 0x08

    ~SharedEntities_14054BB70()
    {
        if (pRep)
        {
            if (_InterlockedDecrement(&pRep->nUses) == 0)
            {
                pRep->Destroy();
                if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

// Switches the owner of every listed entity that has the component off or on.
// 0x000000014054BB70
void sub_000000014054BB70(SharedEntities_14054BB70 tEntities, bool bOff)
{
    Registry_140548960* pRegistry = (Registry_140548960*)sub_00000001406DB100();
    unsigned int* pEnd = tEntities.pObject->pEntities + tEntities.pObject->nCount;
    for (unsigned int* p = tEntities.pObject->pEntities; p != pEnd; ++p)
    {
        unsigned int nEntity = *p;
        Component_14054BB70* pComponent = pRegistry->Assure().TryGet(nEntity);
        if (pComponent && pComponent->pOwner)
            sub_00000001409534A0(pComponent->pOwner, bOff);
    }
}
