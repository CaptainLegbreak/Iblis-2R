// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_141388ED0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141388ED0
{
	InsertResult_141388ED0 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141388ED0
{
public:
	virtual ~Lock_141388ED0();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141388ED0
{
	Lock_141388ED0* pLock;
	ScopedLock_141388ED0(Lock_141388ED0* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141388ED0() { pLock->Unlock(); }
};

struct Owner_141388ED0
{
	char pad00[0x20];
	Lock_141388ED0* pLock;   // +0x20
	char pad28[0x270];
	Set_141388ED0 tSet;   // +0x298

	void Add(struct Item_141388ED0* pItem);
};

// 0x0000000141388ED0
void Owner_141388ED0::Add(Item_141388ED0* pItem)
{
	ScopedLock_141388ED0 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

