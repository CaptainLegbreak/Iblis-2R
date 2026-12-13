struct sub_000000014136D270_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014136D270_Guard
{
    sub_000000014136D270_Lock* m_pLock;
    sub_000000014136D270_Guard(sub_000000014136D270_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014136D270_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014136D270_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014136D270_Lock* pLock;
    unsigned char aUnknown28[128];
    void* value;
};

// 0x000000014136D270
void* sub_000000014136D270(sub_000000014136D270_Object* pObject)
{
    sub_000000014136D270_Guard guard(pObject->pLock);
    return pObject->value;
}
