struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_14024ECE0{void* pData;long long nSize,nCapacity;};
struct Entry_14024ECE0{Buffer_14024ECE0 tFirst,tSecond;};
void sub_000000014024ECE0(Entry_14024ECE0*,Entry_14024ECE0*); // 0x000000014024ECE0
void sub_00000001402670A0(Buffer_14024ECE0*,const Buffer_14024ECE0*); // 0x00000001402670A0
void sub_000000014024D5D0(Buffer_14024ECE0*,const Buffer_14024ECE0*); // 0x000000014024D5D0
inline void* operator new(unsigned long long,void* p) noexcept{return p;}
struct First2BD5D0:Buffer_14024ECE0{First2BD5D0(const Buffer_14024ECE0& source){pData=0;nSize=0;nCapacity=0;sub_00000001402670A0(this,&source);}};
struct Second2BD5D0:Buffer_14024ECE0{Second2BD5D0(const Buffer_14024ECE0& source){pData=0;nSize=0;nCapacity=0;sub_000000014024D5D0(this,&source);}};
struct Moved2BD5D0{First2BD5D0 first;Second2BD5D0 second;Moved2BD5D0(const Entry_14024ECE0& source):first(source.tFirst),second(source.tSecond){}};
struct Array2BD5D0{Entry_14024ECE0* data;long long size,capacity;};
// 0x00000001402BD5D0
void sub_00000001402BD5D0(Array2BD5D0* a,Entry_14024ECE0* out){auto end=a->data+a->size;for(auto p=a->data;p!=end;++p,++out){new(out) Moved2BD5D0(*p);}sub_000000014024ECE0(a->data,a->data+a->size);if(a->capacity>=0){auto data=a->data;sub_0000000140BB4BD0()->Free(data);a->data=0;}}
