// Adds an item to the owner's set while holding the owner's lock.
struct InsertResult_14137B200
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_14137B200
{
	InsertResult_14137B200 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_14137B200
{
public:
	virtual ~Lock_14137B200();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_14137B200
{
	Lock_14137B200* pLock;
	ScopedLock_14137B200(Lock_14137B200* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_14137B200() { pLock->Unlock(); }
};

struct Owner_14137B200
{
	char pad00[0x20];
	Lock_14137B200* pLock;   // +0x20
	char pad28[0x1F8];
	Set_14137B200 tSet;   // +0x220

	void Add(struct Item_14137B200* pItem);
};

// 0x000000014137B200
void Owner_14137B200::Add(Item_14137B200* pItem)
{
	ScopedLock_14137B200 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

