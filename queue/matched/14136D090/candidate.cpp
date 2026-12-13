struct sub_000000014136D090_Entry
{
    void* pUnknown00;
    void* pValue;
};

struct sub_000000014136D090_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_000000014136D090_Guard
{
    sub_000000014136D090_Lock* m_pLock;
    sub_000000014136D090_Guard(sub_000000014136D090_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_000000014136D090_Guard() { m_pLock->Unlock(); }
};

struct sub_000000014136D090_Object
{
    unsigned char aUnknown00[0x20];
    sub_000000014136D090_Lock* pLock;
    unsigned char aUnknown28[0x78];
    sub_000000014136D090_Entry* pEntry;
};

// 0x000000014136D090
bool sub_000000014136D090(sub_000000014136D090_Object* pObject)
{
    sub_000000014136D090_Guard guard(pObject->pLock);
    return pObject->pEntry->pValue != nullptr;
}
