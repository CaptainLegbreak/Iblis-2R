struct sub_00000001412F9A40_Data
{
    unsigned char aUnknown00[0xC0];
    unsigned int nValue;
};

struct sub_00000001412F9A40_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412F9A40_Guard
{
    sub_00000001412F9A40_Lock* m_pLock;
    sub_00000001412F9A40_Guard(sub_00000001412F9A40_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412F9A40_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412F9A40_Object
{
    unsigned char aUnknown00[0x8];
    sub_00000001412F9A40_Lock* pLock;
    sub_00000001412F9A40_Data* pData;
};

// 0x00000001412F9A40
unsigned int sub_00000001412F9A40(sub_00000001412F9A40_Object* pObject)
{
    sub_00000001412F9A40_Guard guard(pObject->pLock);
    return pObject->pData->nValue;
}
