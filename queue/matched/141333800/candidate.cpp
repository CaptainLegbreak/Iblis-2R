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

struct Owner_141333800
{
	char pad00[0x10];
	Lock_141333800* pLock;   // +0x10
	char pad18[0x20];
	Set_141333800 tSet;   // +0x38

	void Add(struct Item_141333800* pItem);
};

// 0x0000000141333800
void Owner_141333800::Add(Item_141333800* pItem)
{
	ScopedLock_141333800 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

