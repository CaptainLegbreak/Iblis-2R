// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_141374860
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141374860
{
	InsertResult_141374860 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141374860
{
public:
	virtual ~Lock_141374860();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141374860
{
	Lock_141374860* pLock;
	ScopedLock_141374860(Lock_141374860* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141374860() { pLock->Unlock(); }
};

struct Owner_141374860
{
	char pad00[0x8];
	Lock_141374860* pLock;   // +0x8
	char pad10[0x98];
	Set_141374860 tSet;   // +0xA8

	void Add(struct Item_141374860* pItem);
};

// 0x0000000141374860
void Owner_141374860::Add(Item_141374860* pItem)
{
	ScopedLock_141374860 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

