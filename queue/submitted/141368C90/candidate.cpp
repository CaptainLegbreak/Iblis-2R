struct InsertResult_141368C90
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141368C90
{
	InsertResult_141368C90 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141368C90
{
public:
	virtual ~Lock_141368C90();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141368C90
{
	Lock_141368C90* pLock;
	ScopedLock_141368C90(Lock_141368C90* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141368C90() { pLock->Unlock(); }
};

struct Owner_141368C90
{
	char pad00[0x8];
	Lock_141368C90* pLock;   // +0x08
	char pad10[0x20];
	Set_141368C90 tSet;   // +0x30

	void Add(struct Item_141368C90* pItem);
};

// 0x0000000141368C90
void Owner_141368C90::Add(Item_141368C90* pItem)
{
	ScopedLock_141368C90 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

