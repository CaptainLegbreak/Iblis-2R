struct sub_0000000141333BE0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141333BE0_Guard
{
    sub_0000000141333BE0_Lock* m_pLock;
    sub_0000000141333BE0_Guard(sub_0000000141333BE0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141333BE0_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141333BE0_Object
{
    unsigned char aUnknown00[0x10];
    sub_0000000141333BE0_Lock* pLock;
    unsigned char aUnknown18[88];
    unsigned short value;
};

// 0x0000000141333BE0
unsigned short sub_0000000141333BE0(sub_0000000141333BE0_Object* pObject)
{
    sub_0000000141333BE0_Guard guard(pObject->pLock);
    return pObject->value;
}
