#include <new>
struct Element{unsigned long long a,b;unsigned count,unknown;Element():count(0){}static void* operator new(unsigned long long,void*where)noexcept{return where;}};
struct Array{Element*data;unsigned size,capacity;bool sub_0000000140FB4490(unsigned);};
bool sub_00000001407EFEA0(Array*,unsigned); // 0x00000001407EFEA0
inline bool Ensure(Array*self,unsigned requested){unsigned capacity=self->capacity;if(!capacity)return sub_00000001407EFEA0(self,requested);if(requested<=capacity)return true;unsigned grown;if(!requested)grown=8;else{grown=requested+8+(requested>>1);if(grown<requested)return false;}return sub_00000001407EFEA0(self,grown);}
// non-original: ordinary signed construction-range boundary preserves actual end-index/count arithmetic.
inline void ConstructNew(Element*data,unsigned long long end,long long delta){if(delta<0){end+=delta;auto p=data+end;unsigned long long remaining=-delta;do{auto constructed=new(p)Element;p=constructed+1;}while(--remaining);}}
// Inferred24B element with real count10 default constructor; class-specific nullable placement retains observed construction guard.
// 0x0000000140FB4490
bool Array::sub_0000000140FB4490(unsigned requested){auto self=this;unsigned old=self->size;if(requested>old){if(!Ensure(self,requested))return false;// non-original: readonly data snapshot retains observed load before signed range-count test.
auto data=*reinterpret_cast<Element* volatile const*>(&self->data);long long delta=static_cast<int>(old-requested);ConstructNew(data,requested,delta);}self->size=requested;return true;}





