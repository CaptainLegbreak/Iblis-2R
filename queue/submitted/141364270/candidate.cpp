
struct sub_0000000141364270_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141364270_Guard
{
    sub_0000000141364270_Lock* m_pLock;
    sub_0000000141364270_Guard(sub_0000000141364270_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141364270_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141364270_Object
{
    unsigned char aUnknown00[0x20];
    sub_0000000141364270_Lock* pLock;
};
void sub_00000001413646D0(sub_0000000141364270_Object* pObject, void* pArg1, void* pArg2);   // 0x00000001413646D0

// 0x0000000141364270
void sub_0000000141364270(sub_0000000141364270_Object* pObject)
{
    sub_0000000141364270_Guard guard(pObject->pLock);
    sub_00000001413646D0(pObject, nullptr, nullptr);
}
