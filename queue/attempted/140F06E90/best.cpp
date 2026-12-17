// non-original: inferred signed-delta construction helper preserves observed reverse resize adjustment.
struct Array_1407E47E0{void*pData;unsigned nSize,nCapacity;bool Resize(unsigned);};
bool sub_00000001407E47E0(Array_1407E47E0*,unsigned); // 0x00000001407E47E0
inline void*operator new(unsigned long long,void*p)noexcept{return p;}
inline void Construct_140F06E90(int*end,int change){long long delta=change;if(delta<0){auto p=end+delta;unsigned long long count=-delta;while(count){new(p)int(-1);++p;--count;}}}
// 0x0000000140F06E90
bool Array_1407E47E0::Resize(unsigned n){auto a=this;unsigned old=a->nSize;if(n>old){unsigned capacity=a->nCapacity;unsigned requested;if(!capacity)requested=n;else if(n>capacity){if(!n){requested=8;goto reserve;}requested=n+n/2+8;if(requested<n)goto failure;}else goto construct;reserve:if(!sub_00000001407E47E0(a,requested))goto failure;construct:Construct_140F06E90(static_cast<int*>(a->pData)+n,static_cast<int>(old-n));}a->nSize=n;return true;failure:return false;}
