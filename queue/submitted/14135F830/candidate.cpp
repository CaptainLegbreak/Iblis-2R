// Adds an item to the set at +0xB0 under the lock at +0x98.
struct InsertResult_141333800
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141333800
{
	InsertResult_141333800 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141333800
{
public:
	virtual ~Lock_141333800();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141333800
{
	Lock_141333800* pLock;
	ScopedLock_141333800(Lock_141333800* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141333800() { pLock->Unlock(); }
};

struct Owner_14135F830
{
	char pad00[0x98];
	Lock_141333800* pLock;   // +0x98
	char padA0[0x10];
	Set_141333800 tSet;      // +0xB0

	void Add(struct Item_14135F830* pItem);
};

// 0x000000014135F830
void Owner_14135F830::Add(Item_14135F830* pItem)
{
	ScopedLock_141333800 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}
