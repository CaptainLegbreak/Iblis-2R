struct sub_00000001412E0D70_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412E0D70_Guard
{
    sub_00000001412E0D70_Lock* m_pLock;
    sub_00000001412E0D70_Guard(sub_00000001412E0D70_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412E0D70_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412E0D70_Object
{
    unsigned char aUnknown00[0x28];
    sub_00000001412E0D70_Lock* pLock;
    unsigned char aUnknown30[0x80 - 0x30];
    void* value;
};

// 0x00000001412E0D70
void* sub_00000001412E0D70(sub_00000001412E0D70_Object* pObject)
{
    sub_00000001412E0D70_Guard guard(pObject->pLock);
    return pObject->value;
}
