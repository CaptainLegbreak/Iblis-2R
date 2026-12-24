struct sub_00000001412DE670_Entry
{
    void* pUnknown00;
    void* pValue;
};

struct sub_00000001412DE670_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412DE670_Guard
{
    sub_00000001412DE670_Lock* m_pLock;
    sub_00000001412DE670_Guard(sub_00000001412DE670_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412DE670_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412DE670_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412DE670_Lock* pLock;
    unsigned char aUnknown28[0x80];
    sub_00000001412DE670_Entry* pEntry;
};

// 0x00000001412DE670
bool sub_00000001412DE670(sub_00000001412DE670_Object* pObject)
{
    sub_00000001412DE670_Guard guard(pObject->pLock);
    return pObject->pEntry->pValue != nullptr;
}
