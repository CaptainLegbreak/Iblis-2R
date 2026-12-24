struct sub_00000001412F2350_Item
{
    unsigned char aData[0xA0];
};
void sub_00000001412F4300(sub_00000001412F2350_Item* pBegin, sub_00000001412F2350_Item* pEnd);   // 0x00000001412F4300
struct sub_00000001412F2350_List
{
    sub_00000001412F2350_Item* pItems;
    unsigned long long nCount;
    void Clear()
    {
        sub_00000001412F4300(pItems, pItems + nCount);
        nCount = 0;
    }
};

struct sub_00000001412F2350_Lock
{
    virtual void Slot00();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct sub_00000001412F2350_Guard
{
    sub_00000001412F2350_Lock* m_pLock;
    sub_00000001412F2350_Guard(sub_00000001412F2350_Lock* pLock) : m_pLock(pLock) { m_pLock->Lock(0); }
    ~sub_00000001412F2350_Guard() { m_pLock->Unlock(); }
};

struct sub_00000001412F2350_Object
{
    unsigned char aUnknown00[0x20];
    sub_00000001412F2350_Lock* pLock;
    unsigned char aUnknown28[0x3A0];
    sub_00000001412F2350_List list;
    unsigned char aUnknown3D0[0x8];
    bool bActive;
};

// 0x00000001412F2350
void sub_00000001412F2350(sub_00000001412F2350_Object* pObject)
{
    sub_00000001412F2350_Guard guard(pObject->pLock);
    pObject->bActive = false;
    pObject->list.Clear();
}
