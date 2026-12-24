// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_1412EC9B0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412EC9B0
{
	InsertResult_1412EC9B0 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412EC9B0
{
public:
	virtual ~Lock_1412EC9B0();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412EC9B0
{
	Lock_1412EC9B0* pLock;
	ScopedLock_1412EC9B0(Lock_1412EC9B0* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412EC9B0() { pLock->Unlock(); }
};

struct Owner_1412EC9B0
{
	char pad00[0x20];
	Lock_1412EC9B0* pLock;   // +0x20
	char pad28[0x1F8];
	Set_1412EC9B0 tSet;   // +0x220

	void Add(struct Item_1412EC9B0* pItem);
};

// 0x00000001412EC9B0
void Owner_1412EC9B0::Add(Item_1412EC9B0* pItem)
{
	ScopedLock_1412EC9B0 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

