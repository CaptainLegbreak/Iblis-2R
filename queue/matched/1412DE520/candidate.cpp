struct InsertResult_1412DE520
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412DE520
{
	InsertResult_1412DE520 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

class Lock_1412DE520
{
public:
	virtual ~Lock_1412DE520();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_1412DE520
{
	Lock_1412DE520* pLock;
	ScopedLock_1412DE520(Lock_1412DE520* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_1412DE520() { pLock->Unlock(); }
};

struct Owner_1412DE520
{
	char pad00[0x20];
	Lock_1412DE520* pLock;   // +0x20
	char pad28[0x20];
	Set_1412DE520 tSet;   // +0x48

	void Add(struct Item_1412DE520* pItem);
};

// 0x00000001412DE520
void Owner_1412DE520::Add(Item_1412DE520* pItem)
{
	ScopedLock_1412DE520 tGuard(pLock);
	tSet.sub_000000014128D4E0(pItem);
}

