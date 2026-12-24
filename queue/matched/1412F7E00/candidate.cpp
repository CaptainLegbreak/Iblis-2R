class Lock_1412F7E00
{
public:
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};


struct Result141286790
{
    void* pNode;
    void* pUnk8;
    bool bInserted;
};

Result141286790* sub_000000014128D4E0(void* pTable, Result141286790* pResult, void** ppKey);   // 0x000000014128D4E0

struct Table_1412F7E00
{
    void Insert(void* pKey)
    {
        Result141286790 tResult;
        sub_000000014128D4E0(this, &tResult, &pKey);
    }
};

struct Owner_1412F7E00
{
    char aUnknown00[0x40];
    Lock_1412F7E00* pLock;
    char aUnknown48[0x20];
    Table_1412F7E00 tTable;
};

struct Guard_1412F7E00
{
    Lock_1412F7E00* pLock;
    explicit Guard_1412F7E00(Lock_1412F7E00* pTarget) : pLock(pTarget) { pLock->Lock(0); }
    ~Guard_1412F7E00() { pLock->Unlock(); }
};

// 0x00000001412F7E00
void sub_00000001412F7E00(Owner_1412F7E00* pOwner, void* pKey)
{
    Guard_1412F7E00 tGuard(pOwner->pLock);
    pOwner->tTable.Insert(pKey);
}
