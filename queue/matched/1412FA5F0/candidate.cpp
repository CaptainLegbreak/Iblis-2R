struct sub_00000001412FA5F0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412FA5F0_Guard
{
    sub_00000001412FA5F0_Lock* m_pLock;
    sub_00000001412FA5F0_Guard(sub_00000001412FA5F0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412FA5F0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412FA5F0_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412FA5F0_Lock* pLock;
    unsigned char aUnknown28[0x298];
    bool value;
};

// 0x00000001412FA5F0
bool sub_00000001412FA5F0(sub_00000001412FA5F0_Object* pObject)
{
    sub_00000001412FA5F0_Guard guard(pObject->pLock);
    return pObject->value;
}
