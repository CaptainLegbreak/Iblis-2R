
struct sub_00000001412DE6C0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412DE6C0_Guard
{
    sub_00000001412DE6C0_Lock* m_pLock;
    sub_00000001412DE6C0_Guard(sub_00000001412DE6C0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412DE6C0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412DE6C0_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412DE6C0_Lock* pLock;       // 0x20
    unsigned char aUnknown28[0xA8 - 0x28];
    void** ppValue;                         // 0xA8
};

// 0x00000001412DE6C0
void* sub_00000001412DE6C0(sub_00000001412DE6C0_Object* pObject)
{
    sub_00000001412DE6C0_Guard guard(pObject->pLock);
    return *pObject->ppValue;
}
