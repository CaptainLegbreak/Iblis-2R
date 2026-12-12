struct sub_000000014137B390_Source
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
};

struct sub_000000014137B390_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014137B390_Guard
{
    sub_000000014137B390_Lock* m_pLock;
    sub_000000014137B390_Guard(sub_000000014137B390_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014137B390_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014137B390_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014137B390_Lock* pLock;
    unsigned char aUnknown28[0x18];
    sub_000000014137B390_Source* pSource;
};

// 0x000000014137B390
void sub_000000014137B390(sub_000000014137B390_Object* pObject)
{
    sub_000000014137B390_Guard guard(pObject->pLock);
    pObject->pSource->Slot07();
}
