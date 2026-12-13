struct sub_0000000141380BA0_Item
{
    unsigned char aData[0xA0];
};
void sub_0000000141382AF0(sub_0000000141380BA0_Item* pBegin, sub_0000000141380BA0_Item* pEnd);   // 0x0000000141382AF0
struct sub_0000000141380BA0_List
{
    sub_0000000141380BA0_Item* pItems;
    unsigned long long nCount;
    void Clear()
    {
        sub_0000000141382AF0(pItems, pItems + nCount);
        nCount = 0;
    }
};

struct sub_0000000141380BA0_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_0000000141380BA0_Guard
{
    sub_0000000141380BA0_Lock* m_pLock;
    sub_0000000141380BA0_Guard(sub_0000000141380BA0_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_0000000141380BA0_Guard() { m_pLock->Unlock(); }
};

struct sub_0000000141380BA0_Object
{
    unsigned char aUnknown00[0x20];
    sub_0000000141380BA0_Lock* pLock;
    unsigned char aUnknown28[0x398];
    sub_0000000141380BA0_List list;
    unsigned char aUnknown3D0[0x8];
    bool bActive;
};

// 0x0000000141380BA0
void sub_0000000141380BA0(sub_0000000141380BA0_Object* pObject)
{
    sub_0000000141380BA0_Guard guard(pObject->pLock);
    pObject->bActive = false;
    pObject->list.Clear();
}
