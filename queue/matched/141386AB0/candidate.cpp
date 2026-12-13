class Lock_141386AB0
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};


struct Result14130BC50
{
    void* pNode;
    void* pUnk8;
    bool bInserted;
};

Result14130BC50* sub_0000000141313A70(void* pTable, Result14130BC50* pResult, void** ppKey);   // 0x0000000141313A70

struct Table_141386AB0
{
    void Insert(void* pKey)
    {
        Result14130BC50 tResult;
        sub_0000000141313A70(this, &tResult, &pKey);
    }
};

struct Owner_141386AB0
{
    char aUnknown00[0x40];
    Lock_141386AB0* pLock;
    char aUnknown48[0x20];
    Table_141386AB0 tTable;
};

struct Guard_141386AB0
{
    Lock_141386AB0* pLock;
    explicit Guard_141386AB0(Lock_141386AB0* pTarget) : pLock(pTarget) { pLock->Lock(0); }
    ~Guard_141386AB0() { pLock->Unlock(); }
};

// 0x0000000141386AB0
void sub_0000000141386AB0(Owner_141386AB0* pOwner, void* pKey)
{
    Guard_141386AB0 tGuard(pOwner->pLock);
    pOwner->tTable.Insert(pKey);
}
