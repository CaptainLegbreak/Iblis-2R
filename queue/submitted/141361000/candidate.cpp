struct InsertResult_141361000
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_141361000
{
	InsertResult_141361000 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_141361000
{
public:
	virtual ~Lock_141361000();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_141361000
{
	Lock_141361000* pLock;
	ScopedLock_141361000(Lock_141361000* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_141361000() { pLock->Unlock(); }
};

struct Owner_141361000
{
	char pad00[0x20];
	Lock_141361000* pLock;   // +0x20
	char pad28[0x30];
	Set_141361000 tSet;   // +0x58

	void Add(struct Item_141361000* pItem);
};

// 0x0000000141361000
void Owner_141361000::Add(Item_141361000* pItem)
{
	ScopedLock_141361000 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

