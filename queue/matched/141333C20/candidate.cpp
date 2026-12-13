struct sub_0000000141333C20_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141333C20_Guard
{
    sub_0000000141333C20_Lock* m_pLock;
    sub_0000000141333C20_Guard(sub_0000000141333C20_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141333C20_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141333C20_Object
{
    unsigned char aUnknown00[0x10];
    sub_0000000141333C20_Lock* pLock;
    unsigned char aUnknown18[80];
    void* value;
};

// 0x0000000141333C20
void* sub_0000000141333C20(sub_0000000141333C20_Object* pObject)
{
    sub_0000000141333C20_Guard guard(pObject->pLock);
    return pObject->value;
}
