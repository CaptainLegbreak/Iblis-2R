struct sub_00000001413812F0_Part
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
};
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910

struct sub_00000001413812F0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001413812F0_Guard
{
    sub_00000001413812F0_Lock* m_pLock;
    sub_00000001413812F0_Guard(sub_00000001413812F0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001413812F0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001413812F0_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001413812F0_Lock* pLock;
    unsigned char aUnknown28[0x1E8];
    unsigned char aPart210[0x1D0];
    unsigned char aPart3E0[8];
};

// 0x00000001413812F0
void sub_00000001413812F0(sub_00000001413812F0_Object* pObject)
{
    sub_00000001413812F0_Guard guard(pObject->pLock);
    sub_00000001404D4910((SharedPtr_1404D4910*)pObject->aPart3E0);
    reinterpret_cast<sub_00000001413812F0_Part*>(pObject->aPart210)->Slot10();
}
