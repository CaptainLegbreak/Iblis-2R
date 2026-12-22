inline void* operator new(unsigned long long,void* p) noexcept {return p;}
struct Array_1407E47E0{void* pData;unsigned int nSize,nCapacity;};
bool sub_00000001407E47E0(Array_1407E47E0*,unsigned int); // 0x00000001407E47E0
inline bool Ensure_140F06E90(Array_1407E47E0* p,unsigned int n){if(!p->nCapacity)return sub_00000001407E47E0(p,n);if(n>p->nCapacity){unsigned int nGrow;if(!n)nGrow=8;else{nGrow=n+8+(n>>1);if(nGrow<n)return false;}if(!sub_00000001407E47E0(p,nGrow))return false;}return true;}
// 0x0000000140F06E90
bool sub_0000000140F06E90(Array_1407E47E0* p,unsigned int n)
{
 unsigned int nOld=p->nSize;
 if(n>nOld){if(!Ensure_140F06E90(p,n))return false;long long nDelta=(int)(nOld-n);unsigned int* pEnd=(unsigned int*)p->pData+n;unsigned int nEmpty=0xFFFFFFFF;for(;nDelta<0;++nDelta){unsigned int* pPlace=pEnd+nDelta;new(pPlace)unsigned int(nEmpty);}}
 p->nSize=n;return true;
}

