struct sub_00000001412EDA40_Source
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
};

struct sub_00000001412EDA40_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412EDA40_Guard
{
    sub_00000001412EDA40_Lock* m_pLock;
    sub_00000001412EDA40_Guard(sub_00000001412EDA40_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412EDA40_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412EDA40_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412EDA40_Lock* pLock;
    unsigned char aUnknown28[0x28];
    sub_00000001412EDA40_Source* pSource;
};

// 0x00000001412EDA40
void sub_00000001412EDA40(sub_00000001412EDA40_Object* pObject)
{
    sub_00000001412EDA40_Guard guard(pObject->pLock);
    pObject->pSource->Slot02();
}
