
struct sub_000000014136D230_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014136D230_Guard
{
    sub_000000014136D230_Lock* m_pLock;
    sub_000000014136D230_Guard(sub_000000014136D230_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014136D230_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014136D230_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014136D230_Lock* pLock;
};
void* sub_000000014136D0E0(sub_000000014136D230_Object* pObject);   // 0x000000014136D0E0

// 0x000000014136D230
void* sub_000000014136D230(sub_000000014136D230_Object* pObject)
{
    sub_000000014136D230_Guard guard(pObject->pLock);
    return sub_000000014136D0E0(pObject);
}
