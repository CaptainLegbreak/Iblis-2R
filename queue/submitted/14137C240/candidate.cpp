struct sub_000000014137C240_Source
{
    virtual void Slot00();
    virtual bool Slot01();
};

struct sub_000000014137C240_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014137C240_Guard
{
    sub_000000014137C240_Lock* m_pLock;
    sub_000000014137C240_Guard(sub_000000014137C240_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014137C240_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014137C240_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014137C240_Lock* pLock;
    unsigned char aUnknown28[0x28];
    sub_000000014137C240_Source* pSource;
};

// 0x000000014137C240
bool sub_000000014137C240(sub_000000014137C240_Object* pObject)
{
    sub_000000014137C240_Guard guard(pObject->pLock);
    return pObject->pSource->Slot01();
}
