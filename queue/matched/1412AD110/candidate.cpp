struct sub_00000001412AD110_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412AD110_Guard
{
    sub_00000001412AD110_Lock* m_pLock;
    sub_00000001412AD110_Guard(sub_00000001412AD110_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412AD110_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412AD110_Object
{
    unsigned char aUnknown00[0x10];
    sub_00000001412AD110_Lock* pLock;
    unsigned char aUnknown18[0x60];
    unsigned short value;
};

// 0x00000001412AD110
unsigned short sub_00000001412AD110(sub_00000001412AD110_Object* pObject)
{
    sub_00000001412AD110_Guard guard(pObject->pLock);
    return pObject->value;
}
