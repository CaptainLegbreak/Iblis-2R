struct InsertResult_1412D6570
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412D6570
{
	InsertResult_1412D6570 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412D6570
{
public:
	virtual ~Lock_1412D6570();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412D6570
{
	Lock_1412D6570* pLock;
	ScopedLock_1412D6570(Lock_1412D6570* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412D6570() { pLock->Unlock(); }
};

struct Owner_1412D6570
{
	char pad00[0x20];
	Lock_1412D6570* pLock;   // +0x20
	char pad28[0x30];
	Set_1412D6570 tSet;   // +0x58

	void Add(struct Item_1412D6570* pItem);
};

// 0x00000001412D6570
void Owner_1412D6570::Add(Item_1412D6570* pItem)
{
	ScopedLock_1412D6570 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

