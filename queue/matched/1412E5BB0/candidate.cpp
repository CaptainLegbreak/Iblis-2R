// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_1412E5BB0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412E5BB0
{
	InsertResult_1412E5BB0 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412E5BB0
{
public:
	virtual ~Lock_1412E5BB0();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412E5BB0
{
	Lock_1412E5BB0* pLock;
	ScopedLock_1412E5BB0(Lock_1412E5BB0* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412E5BB0() { pLock->Unlock(); }
};

struct Owner_1412E5BB0
{
	char pad00[0x8];
	Lock_1412E5BB0* pLock;   // +0x8
	char pad10[0x98];
	Set_1412E5BB0 tSet;   // +0xA8

	void Add(struct Item_1412E5BB0* pItem);
};

// 0x00000001412E5BB0
void Owner_1412E5BB0::Add(Item_1412E5BB0* pItem)
{
	ScopedLock_1412E5BB0 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

