inline void* operator new(unsigned long long,void* p) noexcept {return p;}
struct Item_140F30160{unsigned long long a,b;int n;int pad;Item_140F30160():n(0){}};
struct Array_14077ED80{void* pData;unsigned int nSize,nCapacity;};
struct TripleArray_14077ED80;
bool sub_000000014077ED80(TripleArray_14077ED80* p0, unsigned int p1);   // 0x000000014077ED80
inline bool Ensure_140F30160(Array_14077ED80* p,unsigned int n){if(!p->nCapacity)return sub_000000014077ED80((TripleArray_14077ED80*)p, n);if(n>p->nCapacity){unsigned int nGrow;if(!n)nGrow=8;else{nGrow=n+8+(n>>1);if(nGrow<n)return false;}if(!sub_000000014077ED80((TripleArray_14077ED80*)p, nGrow))return false;}return true;}
// 0x0000000140F30160
bool sub_0000000140F30160(Array_14077ED80* p,unsigned int n)
{
 unsigned int nOld=p->nSize;
 if(n>nOld){if(!Ensure_140F30160(p,n))return false;long long nDelta=(int)(nOld-n);Item_140F30160* pEnd=(Item_140F30160*)p->pData+n;for(;nDelta<0;++nDelta){new(pEnd+nDelta)Item_140F30160();}}
 p->nSize=n;return true;
}

