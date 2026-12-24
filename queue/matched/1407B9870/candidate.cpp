#include <utility>
#include <new>
struct Object_14089C0D0;
void Release(void* pItem);   // 0x000000014089C0D0
// iblis: differs the owned object to release is passed here; units that only take its address declare it without parameters

struct Header_1407B9870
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

struct Component_1407B9870
{
    Header_1407B9870 tHeader;
    unsigned short w14 = 0;
    Object_14089C0D0* pObject = nullptr;

    Component_1407B9870() = default;
    Component_1407B9870(const Header_1407B9870& h, unsigned short w, Object_14089C0D0* p) : tHeader(h), w14(w), pObject(p) {}
    Component_1407B9870(Component_1407B9870&& other) noexcept : Component_1407B9870(other.tHeader, other.w14, other.pObject)
    {
        other.pObject = nullptr;
    }
    ~Component_1407B9870()
    {
        if (pObject)
            Release(pObject);
    }
};

struct ComponentVector_1407B9870
{
    Component_1407B9870* pBegin;
    Component_1407B9870* pEnd;
    Component_1407B9870* pCapacity;

    void PushBack(Component_1407B9870&& tValue);
};
// noalias: the link had this function's body and knew that it keeps no pointer to the new value
__declspec(noalias) void sub_00000001407C7740(ComponentVector_1407B9870* pVector, Component_1407B9870* pWhere, Component_1407B9870&& tValue); // 0x00000001407C7740

struct Registry_140538060;
typedef void (*Listener_1407B9870)(void* pInstance, Registry_140538060* pRegistry, unsigned int nEntity);
struct Delegate_1407B9870
{
    Listener_1407B9870 pfnCall;
    void* pInstance;
};

struct Pool_140538060
{
    void* pVtable;                          // 0x00
    unsigned int** pSparse;                 // 0x08
    char unk0x10[0x28];
    ComponentVector_1407B9870 tInstances;   // 0x38
    Delegate_1407B9870* pListenersBegin;    // 0x50
    Delegate_1407B9870* pListenersEnd;      // 0x58
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nEntity);   // 0x00000001404CAC50

struct Registry_140538060
{
    Pool_140538060& Assure(); // 0x0000000140538060
};

inline void ComponentVector_1407B9870::PushBack(Component_1407B9870&& tValue)
{
    if (pEnd != pCapacity) {
        new (pEnd) Component_1407B9870(std::move(tValue));
        ++pEnd;
    } else {
        sub_00000001407C7740(this, pEnd, std::move(tValue));
    }
}

// 0x00000001407B9870
Component_1407B9870* sub_00000001407B9870(Registry_140538060* pRegistry, unsigned int nEntity)
{
    Pool_140538060& tPool = pRegistry->Assure();
    {
        Component_1407B9870 tValue;
        ComponentVector_1407B9870* v = &tPool.tInstances;
        if (v->pEnd != tPool.tInstances.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_1407B9870( std::move(tValue));
            ++v->pEnd;
        }
        else
            sub_00000001407C7740(v, v->pEnd, std::move(tValue));
    }
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(&tPool), nEntity);
    Delegate_1407B9870* pEnd = tPool.pListenersEnd;
    for (Delegate_1407B9870* p = tPool.pListenersBegin; p != pEnd; ++p)
        p->pfnCall(p->pInstance, pRegistry, nEntity);
    unsigned int nIndex = tPool.pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    return &tPool.tInstances.pBegin[nIndex];
}
