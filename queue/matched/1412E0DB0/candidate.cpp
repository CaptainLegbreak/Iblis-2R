struct sub_00000001412E0DB0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412E0DB0_Guard
{
    sub_00000001412E0DB0_Lock* m_pLock;
    sub_00000001412E0DB0_Guard(sub_00000001412E0DB0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412E0DB0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412E0DB0_Object
{
    unsigned char aUnknown00[0x28];
    sub_00000001412E0DB0_Lock* pLock;
    unsigned char aUnknown30[72];
    void* value;
};

// 0x00000001412E0DB0
void* sub_00000001412E0DB0(sub_00000001412E0DB0_Object* pObject)
{
    sub_00000001412E0DB0_Guard guard(pObject->pLock);
    return pObject->value;
}
