struct Lookup_140B34440{unsigned int nIndex;unsigned int* pLink;};
struct Entry_140B34440{unsigned long long nKey,nValue;};
inline unsigned long long Mix_140B34440(unsigned long long h){h^=h>>33;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;return (unsigned int)h^(h>>33);}
struct Map_140B34440{unsigned int* pBuckets;Entry_140B34440* pEntries;unsigned int* pNext;char unk18[8];unsigned int nBuckets;Lookup_140B34440 sub_0000000140B34440(const unsigned long long&);};
// 0x0000000140B34440
Lookup_140B34440 Map_140B34440::sub_0000000140B34440(const unsigned long long& rKey){unsigned long long nKey=rKey;unsigned int* pLink=&pBuckets[Mix_140B34440(nKey)&(nBuckets-1)];unsigned int nIndex=*pLink;while(nIndex!=-1u && pEntries[nIndex].nKey!=nKey){pLink=&pNext[nIndex];nIndex=*pLink;}return {nIndex,pLink};}
