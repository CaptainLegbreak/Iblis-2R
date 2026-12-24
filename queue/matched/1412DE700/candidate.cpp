struct sub_00000001412DE700_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412DE700_Guard
{
    sub_00000001412DE700_Lock* m_pLock;
    sub_00000001412DE700_Guard(sub_00000001412DE700_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412DE700_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412DE700_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412DE700_Lock* pLock;
    unsigned char aUnknown28[0x88];
    void* value;
};

// 0x00000001412DE700
void* sub_00000001412DE700(sub_00000001412DE700_Object* pObject)
{
    sub_00000001412DE700_Guard guard(pObject->pLock);
    return pObject->value;
}
