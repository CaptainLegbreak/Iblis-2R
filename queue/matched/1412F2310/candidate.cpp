struct sub_00000001412F2310_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412F2310_Guard
{
    sub_00000001412F2310_Lock* m_pLock;
    sub_00000001412F2310_Guard(sub_00000001412F2310_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412F2310_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412F2310_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412F2310_Lock* pLock;
    unsigned char aUnknown28[0x3B8];
    bool value;
};

// 0x00000001412F2310
void sub_00000001412F2310(sub_00000001412F2310_Object* pObject)
{
    sub_00000001412F2310_Guard guard(pObject->pLock);
    pObject->value = true;
}
