
struct sub_00000001413884D0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001413884D0_Guard
{
    sub_00000001413884D0_Lock* m_pLock;
    sub_00000001413884D0_Guard(sub_00000001413884D0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001413884D0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001413884D0_Object
{
    unsigned char aUnknown00[0x8];
    sub_00000001413884D0_Lock* pLock;
    void** ppValue;
};

// 0x00000001413884D0
void* sub_00000001413884D0(sub_00000001413884D0_Object* pObject)
{
    sub_00000001413884D0_Guard guard(pObject->pLock);
    return *pObject->ppValue;
}
