class ILock_14136FAF0
{
public:
    virtual void vfunc0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

class Guard_14136FAF0
{
public:
    Guard_14136FAF0(ILock_14136FAF0* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~Guard_14136FAF0() { m_pLock->Unlock(); }
    ILock_14136FAF0* m_pLock;
};

struct Owner_14136FAF0
{
    char pad_0000[0x28];            // 0x00
    ILock_14136FAF0* pLock;         // 0x28
    char pad_0030[0x40];            // 0x30
    char aMap[0x8];                 // 0x70
};

struct Map_1413717E0;
void* sub_00000001413717E0(const Map_1413717E0* pMap, unsigned long long nKey);   // 0x00000001413717E0

// 0x000000014136FAF0
void* sub_000000014136FAF0(Owner_14136FAF0* pOwner, void* pKey)
{
    Guard_14136FAF0 guard(pOwner->pLock);
    return sub_00000001413717E0((const Map_1413717E0*)pOwner->aMap, (unsigned long long)pKey);
}
