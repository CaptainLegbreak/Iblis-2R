struct sub_0000000141388510_Data
{
    unsigned char aUnknown00[0xC0];
    unsigned int nValue;
};

struct sub_0000000141388510_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141388510_Guard
{
    sub_0000000141388510_Lock* m_pLock;
    sub_0000000141388510_Guard(sub_0000000141388510_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141388510_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141388510_Object
{
    unsigned char aUnknown00[0x8];
    sub_0000000141388510_Lock* pLock;
    sub_0000000141388510_Data* pData;
};

// 0x0000000141388510
unsigned int sub_0000000141388510(sub_0000000141388510_Object* pObject)
{
    sub_0000000141388510_Guard guard(pObject->pLock);
    return pObject->pData->nValue;
}
