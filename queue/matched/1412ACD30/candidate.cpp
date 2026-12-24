struct InsertResult_1412ACD30
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412ACD30
{
	InsertResult_1412ACD30 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412ACD30
{
public:
	virtual ~Lock_1412ACD30();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412ACD30
{
	Lock_1412ACD30* pLock;
	ScopedLock_1412ACD30(Lock_1412ACD30* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412ACD30() { pLock->Unlock(); }
};

struct Owner_1412ACD30
{
	char pad00[0x10];
	Lock_1412ACD30* pLock;   // +0x10
	char pad18[0x20];
	Set_1412ACD30 tSet;   // +0x38

	void Add(struct Item_1412ACD30* pItem);
};

// 0x00000001412ACD30
void Owner_1412ACD30::Add(Item_1412ACD30* pItem)
{
	ScopedLock_1412ACD30 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

