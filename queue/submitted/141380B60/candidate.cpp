struct sub_0000000141380B60_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141380B60_Guard
{
    sub_0000000141380B60_Lock* m_pLock;
    sub_0000000141380B60_Guard(sub_0000000141380B60_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141380B60_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141380B60_Object
{
    unsigned char aUnknown00[0x20];
    sub_0000000141380B60_Lock* pLock;
    unsigned char aUnknown28[944];
    bool value;
};

// 0x0000000141380B60
void sub_0000000141380B60(sub_0000000141380B60_Object* pObject)
{
    sub_0000000141380B60_Guard guard(pObject->pLock);
    pObject->value = true;
}
