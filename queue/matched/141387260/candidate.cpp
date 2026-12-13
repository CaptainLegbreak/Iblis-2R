struct sub_0000000141387260_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141387260_Guard
{
    sub_0000000141387260_Lock* m_pLock;
    sub_0000000141387260_Guard(sub_0000000141387260_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141387260_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141387260_Object
{
    unsigned char aUnknown00[0x40];
    sub_0000000141387260_Lock* pLock;
    unsigned char aUnknown48[216];
    void* value;
};

// 0x0000000141387260
void* sub_0000000141387260(sub_0000000141387260_Object* pObject)
{
    sub_0000000141387260_Guard guard(pObject->pLock);
    return pObject->value;
}
