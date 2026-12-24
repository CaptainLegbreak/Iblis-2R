struct sub_00000001412ED9F0_Source
{
    virtual void Slot00();
    virtual bool Slot01();
};

struct sub_00000001412ED9F0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412ED9F0_Guard
{
    sub_00000001412ED9F0_Lock* m_pLock;
    sub_00000001412ED9F0_Guard(sub_00000001412ED9F0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412ED9F0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412ED9F0_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412ED9F0_Lock* pLock;
    unsigned char aUnknown28[0x28];
    sub_00000001412ED9F0_Source* pSource;
};

// 0x00000001412ED9F0
bool sub_00000001412ED9F0(sub_00000001412ED9F0_Object* pObject)
{
    sub_00000001412ED9F0_Guard guard(pObject->pLock);
    return pObject->pSource->Slot01();
}
