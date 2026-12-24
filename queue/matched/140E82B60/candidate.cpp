inline void* operator new(unsigned long long,void* p) noexcept {return p;}
struct Array_1407736C0{void* pData;unsigned int nSize,nCapacity;};
bool sub_00000001407736C0(Array_1407736C0*,unsigned int); // 0x00000001407736C0
inline bool Ensure_140E82B60(Array_1407736C0* p,unsigned int n){if(!p->nCapacity)return sub_00000001407736C0(p,n);if(n>p->nCapacity){unsigned int nGrow;if(!n)nGrow=8;else{nGrow=n+8+(n>>1);if(nGrow<n)return false;}if(!sub_00000001407736C0(p,nGrow))return false;}return true;}
// 0x0000000140E82B60
bool sub_0000000140E82B60(Array_1407736C0* p,unsigned int n)
{
 unsigned int nOld=p->nSize;
 if(n>nOld){if(!Ensure_140E82B60(p,n))return false;long long nDelta=(int)(nOld-n);unsigned int* pEnd=(unsigned int*)p->pData+n;unsigned int nEmpty=0xFFFFFFFF;for(;nDelta<0;++nDelta){unsigned int* pPlace=pEnd+nDelta;new(pPlace)unsigned int(nEmpty);}}
 p->nSize=n;return true;
}

