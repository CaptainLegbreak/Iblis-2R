
struct sub_00000001412D83C0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412D83C0_Guard
{
    sub_00000001412D83C0_Lock* m_pLock;
    sub_00000001412D83C0_Guard(sub_00000001412D83C0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412D83C0_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412D83C0_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412D83C0_Lock* pLock;
};
void sub_00000001412D8780(sub_00000001412D83C0_Object* pObject, void* pArg1, void* pArg2);   // 0x00000001412D8780

// 0x00000001412D83C0
void sub_00000001412D83C0(sub_00000001412D83C0_Object* pObject)
{
    sub_00000001412D83C0_Guard guard(pObject->pLock);
    sub_00000001412D8780(pObject, nullptr, nullptr);
}
