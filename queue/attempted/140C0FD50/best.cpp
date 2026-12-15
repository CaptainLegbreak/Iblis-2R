// Finds the value stored under this type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is assumed present.
typedef unsigned long long uint64_t;

struct HashNode_140C0FD50
{
	HashNode_140C0FD50* pNext;     // +0x00
	uint64_t nKey;          // +0x08
	void* pValue;           // +0x10
};

struct HashMap_140C0FD50
{
	char pad00[0x38];
	uint64_t nBuckets;      // +0x38
	HashNode_140C0FD50** ppBuckets; // +0x40

	void* Find();
};

extern uint64_t g_000000014199B788;   // 0x000000014199B788

inline uint64_t HashKey_140C0FD50(uint64_t nKey)
{
	nKey ^= nKey >> 33;
	nKey *= 0xFF51AFD7ED558CCDull;
	nKey ^= nKey >> 33;
	nKey *= 0xC4CEB9FE1A85EC53ull;
	nKey ^= nKey >> 33;
	return nKey;
}

// 0x0000000140C0FD50
void* HashMap_140C0FD50::Find()
{
	const uint64_t nKey = g_000000014199B788;
	const uint64_t nMask = nBuckets - 1;
	HashNode_140C0FD50** ppBucket = ppBuckets;
	HashNode_140C0FD50* pNode = ppBucket[HashKey_140C0FD50(nKey) & nMask];
	while (nKey != pNode->nKey)
		pNode = pNode->pNext;
	return pNode->pValue;
}
