struct Lookup_140ABA480{unsigned int nIndex;unsigned int* pLink;};
struct Entry_140ABA480{unsigned long long nKey,nValue;};
inline unsigned long long Mix_140ABA480(unsigned long long h){h^=h>>33;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;return (unsigned int)h^(h>>33);}
struct Map_140ABA480{unsigned int* pBuckets;Entry_140ABA480* pEntries;unsigned int* pNext;char unk18[8];unsigned int nBuckets;Lookup_140ABA480 sub_0000000140ABA480(const unsigned long long&);};
// 0x0000000140ABA480
Lookup_140ABA480 Map_140ABA480::sub_0000000140ABA480(const unsigned long long& rKey){unsigned long long nKey=rKey;unsigned int* pLink=&pBuckets[Mix_140ABA480(nKey)&(nBuckets-1)];unsigned int nIndex=*pLink;while(nIndex!=-1u && pEntries[nIndex].nKey!=nKey){pLink=&pNext[nIndex];nIndex=*pLink;}return {nIndex,pLink};}
