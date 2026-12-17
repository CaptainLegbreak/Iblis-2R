
## 2r-lanes0709-esk (esk), 2026-12-16 20:48:55

224B real-header handle array copy constructor (firstmanualatomic baseline220B ranked1004). Actual pinned<std::_Ref_count_base::_Incref_nz> and separate Control::TryIncrement method both recover the original CAS loop: immutable control pointer, early returntrue aftersuccessfulCAS, conditional pointerclear ifexpired. Initial inline Handle CAS reloadedcontrol eachloop and useddifferent edges. Remaining original/candidate differ before allocator call: zeroR14/countRBP versus zeroRBP/countR14, one-byte prefix shift makes matcher report a spurious wrongtarget atcall+3E; actualmarkedcallee BBC4BD0 iscorrect. Virtualcallload form is candidate call[vtable+8] versus originalloadslot then callregister. Constructor versus freeclone, two-arg allocatorwrapper, true pinnedheader versus equivalentstdatomic, C++17 inert. Handle's retained control field with cleared object pointer models observed engine semantics; not claiming std::shared_ptr constructor semantics. No wrongABI or bytepatch. Toolbest.cpp may be initial220B; current actualheader source preserved below and is semantically stronger.

```cpp
// iblis: std:c++17
#include <memory>
#include <new>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
using Control=std::_Ref_count_base;
// Retail handle acquisition retains the control field but clears the object pointer when _Incref_nz fails.
struct Handle {void* pointer;Control* control;Handle(const Handle& other):pointer(other.pointer),control(other.control){if(control&&!control->_Incref_nz())pointer=nullptr;}};
inline void* AllocateBytes(unsigned long long bytes,unsigned alignment){auto allocator=sub_0000000140BB4BD0();return allocator->Alloc(bytes,alignment);}
struct Array {Handle* data;unsigned long long size,capacity;Array(const Array&);};
// Copies handles, attempting a strong-reference increment for each non-null control.
// 0x0000000140326280
Array::Array(const Array& source):data(nullptr),size(0),capacity(0){Array* self=this;const Array* other=&source;auto first=other->data;auto last=first+other->size;auto count=last-first;auto allocation=AllocateBytes(count*sizeof(Handle),16);self->data=static_cast<Handle*>(allocation);self->capacity=count&0x7fffffffffffffffull;auto destination=self->data;while(first!=last){new(destination) Handle(*first);++destination;++first;}self->size=count;}

```
