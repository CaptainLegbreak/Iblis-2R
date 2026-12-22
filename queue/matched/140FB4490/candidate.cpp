inline void* operator new(unsigned long long,void* p) noexcept {return p;}
struct Item_140FB4490{unsigned long long a,b;int n;int pad;Item_140FB4490():n(0){}};
struct Array_1407EFEA0{void* pData;unsigned int nSize,nCapacity;};
struct TripleArray_1407EFEA0;
bool sub_00000001407EFEA0(TripleArray_1407EFEA0* p0, unsigned int p1);   // 0x00000001407EFEA0
inline bool Ensure_140FB4490(Array_1407EFEA0* p,unsigned int n){if(!p->nCapacity)return sub_00000001407EFEA0((TripleArray_1407EFEA0*)p, n);if(n>p->nCapacity){unsigned int nGrow;if(!n)nGrow=8;else{nGrow=n+8+(n>>1);if(nGrow<n)return false;}if(!sub_00000001407EFEA0((TripleArray_1407EFEA0*)p, nGrow))return false;}return true;}
// 0x0000000140FB4490
bool sub_0000000140FB4490(Array_1407EFEA0* p,unsigned int n)
{
 unsigned int nOld=p->nSize;
 if(n>nOld){if(!Ensure_140FB4490(p,n))return false;long long nDelta=(int)(nOld-n);Item_140FB4490* pEnd=(Item_140FB4490*)p->pData+n;for(;nDelta<0;++nDelta){new(pEnd+nDelta)Item_140FB4490();}}
 p->nSize=n;return true;
}

