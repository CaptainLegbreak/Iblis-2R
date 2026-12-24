struct InsertResult_1412AB820
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412AB820
{
	InsertResult_1412AB820 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412AB820
{
public:
	virtual ~Lock_1412AB820();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412AB820
{
	Lock_1412AB820* pLock;
	ScopedLock_1412AB820(Lock_1412AB820* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412AB820() { pLock->Unlock(); }
};

struct Owner_1412AB820
{
	char pad00[0x20];
	Lock_1412AB820* pLock;   // +0x20
	char pad28[0x18];
	Set_1412AB820 tSet;   // +0x40

	void Add(struct Item_1412AB820* pItem);
};

// 0x00000001412AB820
void Owner_1412AB820::Add(Item_1412AB820* pItem)
{
	ScopedLock_1412AB820 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

