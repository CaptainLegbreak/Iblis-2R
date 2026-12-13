struct sub_0000000141389020_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141389020_Guard
{
    sub_0000000141389020_Lock* m_pLock;
    sub_0000000141389020_Guard(sub_0000000141389020_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141389020_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141389020_Object
{
    unsigned char aUnknown00[0x20];
    sub_0000000141389020_Lock* pLock;
    unsigned char aUnknown28[656];
    bool value;
};

// 0x0000000141389020
bool sub_0000000141389020(sub_0000000141389020_Object* pObject)
{
    sub_0000000141389020_Guard guard(pObject->pLock);
    return pObject->value;
}
