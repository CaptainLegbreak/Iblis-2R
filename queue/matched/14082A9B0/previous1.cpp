#include <utility>
#include <new>
struct Object_14090D6F0;
void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs the owned object to release is passed here; units that only take its address declare it without parameters

struct Header_14082A9B0
{
    unsigned int n00 = 0;
    unsigned int n04 = 0;
    unsigned int n08 = 0;
    unsigned char b0C = 0;
    unsigned char b0D = 1;
    unsigned char b0E = 0xFF;
    unsigned char b0F = 0xFF;
    unsigned char b10 = 0;
};

struct Component_14082A9B0
{
    Header_14082A9B0 tHeader;
    unsigned short w14 = 0;
    Object_14090D6F0* pObject = nullptr;

    Component_14082A9B0() = default;
    Component_14082A9B0(const Header_14082A9B0& h, unsigned short w, Object_14090D6F0* p) : tHeader(h), w14(w), pObject(p) {}
    Component_14082A9B0(Component_14082A9B0&& other) noexcept : Component_14082A9B0(other.tHeader, other.w14, other.pObject)
    {
        other.pObject = nullptr;
    }
    ~Component_14082A9B0()
    {
        if (pObject)
            sub_000000014090D6F0(pObject);
    }
};

struct ComponentVector_14082A9B0
{
    Component_14082A9B0* pBegin;
    Component_14082A9B0* pEnd;
    Component_14082A9B0* pCapacity;

    void PushBack(Component_14082A9B0&& tValue);
};
// noalias: the link had this function's body and knew that it keeps no pointer to the new value
__declspec(noalias) void sub_0000000140838900(ComponentVector_14082A9B0* pVector, Component_14082A9B0* pWhere, Component_14082A9B0&& tValue); // 0x0000000140838900

struct Registry_1405A6990;
typedef void (*Listener_14082A9B0)(void* pInstance, Registry_1405A6990* pRegistry, unsigned int nEntity);
struct Delegate_14082A9B0
{
    Listener_14082A9B0 pfnCall;
    void* pInstance;
};

struct Pool_1405A6990
{
    void* pVtable;                          // 0x00
    unsigned int** pSparse;                 // 0x08
    char unk0x10[0x28];
    ComponentVector_14082A9B0 tInstances;   // 0x38
    Delegate_14082A9B0* pListenersBegin;    // 0x50
    Delegate_14082A9B0* pListenersEnd;      // 0x58
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pStorage, int nEntity);   // 0x00000001405394F0

struct Registry_1405A6990
{
    Pool_1405A6990& Assure(); // 0x00000001405A6990
};

inline void ComponentVector_14082A9B0::PushBack(Component_14082A9B0&& tValue)
{
    if (pEnd != pCapacity) {
        new (pEnd) Component_14082A9B0(std::move(tValue));
        ++pEnd;
    } else {
        sub_0000000140838900(this, pEnd, std::move(tValue));
    }
}

// 0x000000014082A9B0
Component_14082A9B0* sub_000000014082A9B0(Registry_1405A6990* pRegistry, unsigned int nEntity)
{
    Pool_1405A6990& tPool = pRegistry->Assure();
    {
        Component_14082A9B0 tValue;
        ComponentVector_14082A9B0* v = &tPool.tInstances;
        if (v->pEnd != tPool.tInstances.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_14082A9B0( std::move(tValue));
            ++v->pEnd;
        }
        else
            sub_0000000140838900(v, v->pEnd, std::move(tValue));
    }
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(&tPool), nEntity);
    Delegate_14082A9B0* pEnd = tPool.pListenersEnd;
    for (Delegate_14082A9B0* p = tPool.pListenersBegin; p != pEnd; ++p)
        p->pfnCall(p->pInstance, pRegistry, nEntity);
    unsigned int nIndex = tPool.pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    return &tPool.tInstances.pBegin[nIndex];
}
