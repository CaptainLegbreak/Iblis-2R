struct sub_00000001412ECB40_Source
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

struct sub_00000001412ECB40_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412ECB40_Guard
{
    sub_00000001412ECB40_Lock* m_pLock;
    sub_00000001412ECB40_Guard(sub_00000001412ECB40_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412ECB40_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412ECB40_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412ECB40_Lock* pLock;
    unsigned char aUnknown28[0x18];
    sub_00000001412ECB40_Source* pSource;
};

// 0x00000001412ECB40
void sub_00000001412ECB40(sub_00000001412ECB40_Object* pObject)
{
    sub_00000001412ECB40_Guard guard(pObject->pLock);
    pObject->pSource->Slot07();
}
