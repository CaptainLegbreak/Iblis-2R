struct sub_0000000141387220_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141387220_Guard
{
    sub_0000000141387220_Lock* m_pLock;
    sub_0000000141387220_Guard(sub_0000000141387220_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141387220_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141387220_Object
{
    unsigned char aUnknown00[0x40];
    sub_0000000141387220_Lock* pLock;
    unsigned char aUnknown48[224];
    unsigned short value;
};

// 0x0000000141387220
unsigned short sub_0000000141387220(sub_0000000141387220_Object* pObject)
{
    sub_0000000141387220_Guard guard(pObject->pLock);
    return pObject->value;
}
