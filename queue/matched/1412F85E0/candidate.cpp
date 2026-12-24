struct sub_00000001412F85E0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412F85E0_Guard
{
    sub_00000001412F85E0_Lock* m_pLock;
    sub_00000001412F85E0_Guard(sub_00000001412F85E0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412F85E0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412F85E0_Object
{
    unsigned char aUnknown00[0x40];
    sub_00000001412F85E0_Lock* pLock;
    unsigned char aUnknown48[0xE0];
    void* value;
};

// 0x00000001412F85E0
void* sub_00000001412F85E0(sub_00000001412F85E0_Object* pObject)
{
    sub_00000001412F85E0_Guard guard(pObject->pLock);
    return pObject->value;
}
