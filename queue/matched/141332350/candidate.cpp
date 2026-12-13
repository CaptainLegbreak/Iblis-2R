struct InsertResult_141332350
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141332350
{
	InsertResult_141332350 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141332350
{
public:
	virtual ~Lock_141332350();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141332350
{
	Lock_141332350* pLock;
	ScopedLock_141332350(Lock_141332350* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141332350() { pLock->Unlock(); }
};

struct Owner_141332350
{
	char pad00[0x20];
	Lock_141332350* pLock;   // +0x20
	char pad28[0x18];
	Set_141332350 tSet;   // +0x40

	void Add(struct Item_141332350* pItem);
};

// 0x0000000141332350
void Owner_141332350::Add(Item_141332350* pItem)
{
	ScopedLock_141332350 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

