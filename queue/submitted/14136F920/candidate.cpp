struct InsertResult_14136F920
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_14136F920
{
	InsertResult_14136F920 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_14136F920
{
public:
	virtual ~Lock_14136F920();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_14136F920
{
	Lock_14136F920* pLock;
	ScopedLock_14136F920(Lock_14136F920* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_14136F920() { pLock->Unlock(); }
};

struct Owner_14136F920
{
	char pad00[0x28];
	Lock_14136F920* pLock;   // +0x28
	char pad30[0x10];
	Set_14136F920 tSet;   // +0x40

	void Add(struct Item_14136F920* pItem);
};

// 0x000000014136F920
void Owner_14136F920::Add(Item_14136F920* pItem)
{
	ScopedLock_14136F920 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

