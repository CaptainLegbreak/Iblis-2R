// Adds an item to the set at +0xB0 under the lock at +0x98.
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

struct Owner_1412D4A60
{
	char pad00[0x98];
	Lock_1412ACD30* pLock;   // +0x98
	char padA0[0x10];
	Set_1412ACD30 tSet;      // +0xB0

	void Add(struct Item_1412D4A60* pItem);
};

// 0x00000001412D4A60
void Owner_1412D4A60::Add(Item_1412D4A60* pItem)
{
	ScopedLock_1412ACD30 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}
