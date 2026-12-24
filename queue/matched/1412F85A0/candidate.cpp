struct sub_00000001412F85A0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412F85A0_Guard
{
    sub_00000001412F85A0_Lock* m_pLock;
    sub_00000001412F85A0_Guard(sub_00000001412F85A0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412F85A0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412F85A0_Object
{
    unsigned char aUnknown00[0x40];
    sub_00000001412F85A0_Lock* pLock;
    unsigned char aUnknown48[0xE8];
    unsigned short value;
};

// 0x00000001412F85A0
unsigned short sub_00000001412F85A0(sub_00000001412F85A0_Object* pObject)
{
    sub_00000001412F85A0_Guard guard(pObject->pLock);
    return pObject->value;
}
