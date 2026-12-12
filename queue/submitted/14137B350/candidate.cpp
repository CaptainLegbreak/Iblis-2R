struct sub_000000014137B350_Source
{
    virtual bool Slot00();
};

struct sub_000000014137B350_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014137B350_Guard
{
    sub_000000014137B350_Lock* m_pLock;
    sub_000000014137B350_Guard(sub_000000014137B350_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014137B350_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014137B350_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014137B350_Lock* pLock;
    unsigned char aUnknown28[0x18];
    sub_000000014137B350_Source* pSource;
};

// 0x000000014137B350
bool sub_000000014137B350(sub_000000014137B350_Object* pObject)
{
    sub_000000014137B350_Guard guard(pObject->pLock);
    return pObject->pSource->Slot00();
}
