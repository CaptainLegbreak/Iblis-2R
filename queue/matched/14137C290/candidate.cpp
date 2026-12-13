struct sub_000000014137C290_Source
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

struct sub_000000014137C290_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014137C290_Guard
{
    sub_000000014137C290_Lock* m_pLock;
    sub_000000014137C290_Guard(sub_000000014137C290_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014137C290_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014137C290_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014137C290_Lock* pLock;
    unsigned char aUnknown28[0x28];
    sub_000000014137C290_Source* pSource;
};

// 0x000000014137C290
void sub_000000014137C290(sub_000000014137C290_Object* pObject)
{
    sub_000000014137C290_Guard guard(pObject->pLock);
    pObject->pSource->Slot02();
}
