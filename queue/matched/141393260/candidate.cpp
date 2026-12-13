// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_141393260
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141393260
{
	InsertResult_141393260 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141393260
{
public:
	virtual ~Lock_141393260();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141393260
{
	Lock_141393260* pLock;
	ScopedLock_141393260(Lock_141393260* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141393260() { pLock->Unlock(); }
};

struct Owner_141393260
{
	char pad00[0x10];
	Lock_141393260* pLock;   // +0x10
	char pad18[0x68];
	Set_141393260 tSet;   // +0x80

	void Add(struct Item_141393260* pItem);
};

// 0x0000000141393260
void Owner_141393260::Add(Item_141393260* pItem)
{
	ScopedLock_141393260 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

