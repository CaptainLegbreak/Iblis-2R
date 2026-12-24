struct sub_00000001412AD150_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412AD150_Guard
{
    sub_00000001412AD150_Lock* m_pLock;
    sub_00000001412AD150_Guard(sub_00000001412AD150_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412AD150_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412AD150_Object
{
    unsigned char aUnknown00[0x10];
    sub_00000001412AD150_Lock* pLock;
    unsigned char aUnknown18[0x58];
    void* value;
};

// 0x00000001412AD150
void* sub_00000001412AD150(sub_00000001412AD150_Object* pObject)
{
    sub_00000001412AD150_Guard guard(pObject->pLock);
    return pObject->value;
}
