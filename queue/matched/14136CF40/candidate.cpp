struct InsertResult_14136CF40
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_14136CF40
{
	InsertResult_14136CF40 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

class Lock_14136CF40
{
public:
	virtual ~Lock_14136CF40();
	virtual void Lock(int nFlags);
	virtual void Unlock();
};

struct ScopedLock_14136CF40
{
	Lock_14136CF40* pLock;
	ScopedLock_14136CF40(Lock_14136CF40* p) : pLock(p) { pLock->Lock(0); }
	~ScopedLock_14136CF40() { pLock->Unlock(); }
};

struct Owner_14136CF40
{
	char pad00[0x20];
	Lock_14136CF40* pLock;   // +0x20
	char pad28[0x20];
	Set_14136CF40 tSet;   // +0x48

	void Add(struct Item_14136CF40* pItem);
};

// 0x000000014136CF40
void Owner_14136CF40::Add(Item_14136CF40* pItem)
{
	ScopedLock_14136CF40 tGuard(pLock);
	tSet.sub_0000000141313A70(pItem);
}

