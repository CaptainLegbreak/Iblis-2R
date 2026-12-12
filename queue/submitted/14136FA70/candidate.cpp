struct sub_000000014136FA70_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014136FA70_Guard
{
    sub_000000014136FA70_Lock* m_pLock;
    sub_000000014136FA70_Guard(sub_000000014136FA70_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014136FA70_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014136FA70_Object
{
    unsigned char aUnknown00[0x28];
    sub_000000014136FA70_Lock* pLock;
    unsigned char aUnknown30[72];
    void* value;
};

// 0x000000014136FA70
void* sub_000000014136FA70(sub_000000014136FA70_Object* pObject)
{
    sub_000000014136FA70_Guard guard(pObject->pLock);
    return pObject->value;
}
