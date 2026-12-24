struct InsertResult_1412DA2C0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412DA2C0
{
	InsertResult_1412DA2C0 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412DA2C0
{
public:
	virtual ~Lock_1412DA2C0();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412DA2C0
{
	Lock_1412DA2C0* pLock;
	ScopedLock_1412DA2C0(Lock_1412DA2C0* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412DA2C0() { pLock->Unlock(); }
};

struct Owner_1412DA2C0
{
	char pad00[0x8];
	Lock_1412DA2C0* pLock;   // +0x08
	char pad10[0x20];
	Set_1412DA2C0 tSet;   // +0x30

	void Add(struct Item_1412DA2C0* pItem);
};

// 0x00000001412DA2C0
void Owner_1412DA2C0::Add(Item_1412DA2C0* pItem)
{
	ScopedLock_1412DA2C0 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

