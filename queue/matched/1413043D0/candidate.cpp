// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_1413043D0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1413043D0
{
	InsertResult_1413043D0 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1413043D0
{
public:
	virtual ~Lock_1413043D0();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1413043D0
{
	Lock_1413043D0* pLock;
	ScopedLock_1413043D0(Lock_1413043D0* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1413043D0() { pLock->Unlock(); }
};

struct Owner_1413043D0
{
	char pad00[0x10];
	Lock_1413043D0* pLock;   // +0x10
	char pad18[0x68];
	Set_1413043D0 tSet;   // +0x80

	void Add(struct Item_1413043D0* pItem);
};

// 0x00000001413043D0
void Owner_1413043D0::Add(Item_1413043D0* pItem)
{
	ScopedLock_1413043D0 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

