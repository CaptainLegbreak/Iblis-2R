struct sub_00000001412ECB00_Source
{
    virtual bool Slot00();
};

struct sub_00000001412ECB00_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412ECB00_Guard
{
    sub_00000001412ECB00_Lock* m_pLock;
    sub_00000001412ECB00_Guard(sub_00000001412ECB00_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412ECB00_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412ECB00_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412ECB00_Lock* pLock;
    unsigned char aUnknown28[0x18];
    sub_00000001412ECB00_Source* pSource;
};

// 0x00000001412ECB00
bool sub_00000001412ECB00(sub_00000001412ECB00_Object* pObject)
{
    sub_00000001412ECB00_Guard guard(pObject->pLock);
    return pObject->pSource->Slot00();
}
