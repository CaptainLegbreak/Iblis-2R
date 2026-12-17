struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Info_14008B000 {unsigned long long size,alignment;bool policy;};
struct Action_14008B000 {virtual void Destroy(int);virtual void Slot1();virtual Info_14008B000 GetInfo()const;virtual void MoveTo(void*);};
struct Callable_14008B000 {union {Tagged14005F1C0 tag;unsigned char storage[40];};
 Action_14008B000* Get(){if(tag.bHeap)return (Action_14008B000*)(tag.nValue&~1ull);return (Action_14008B000*)this;}
 void Clear(){auto object=Get();if(object){object->Destroy(0);sub_000000014005F1C0(&tag);}}
 void Set(void* object){tag.nValue=(unsigned long long)object|1;}
 Callable_14008B000& operator=(Callable_14008B000&&);
};
inline bool Fits_14008B000(const Info_14008B000& info){return info.size<=40 && info.alignment<=8;}
__forceinline void* Allocate_14008B000(unsigned long long size){return sub_0000000140BB4BD0()->Allocate(size,16);}
// Moves a type-erased callable, selecting inline relocation or owned-pointer transfer from its metadata.
// 0x000000014008B000
Callable_14008B000& Callable_14008B000::operator=(Callable_14008B000&& source){Clear();if(auto object=source.Get()){auto info=object->GetInfo();if(info.policy && (Fits_14008B000(info) || !source.tag.bHeap)){const unsigned long long size=info.size;void* place=Fits_14008B000(info)?this:Allocate_14008B000(size);if(place!=this)Set(place);object->MoveTo(place);source.Clear();}else {Set(source.Get());source.tag.nValue=1;}}return *this;}
