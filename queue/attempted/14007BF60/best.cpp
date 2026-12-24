struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Info_14007BF60 {unsigned long long size,alignment;bool policy;};
struct Action_14007BF60 {virtual void Destroy(int);virtual void Slot1();virtual Info_14007BF60 GetInfo()const;virtual void MoveTo(void*);};
struct Callable_14007BF60 {union {Tagged14005F1C0 tag;unsigned char storage[40];};
 Action_14007BF60* Get(){if(tag.bHeap)return (Action_14007BF60*)(tag.nValue&~1ull);return (Action_14007BF60*)this;}
 void Clear(){auto object=Get();if(object){object->Destroy(0);sub_000000014005EF70(&tag);}}
 void Set(void* object){tag.nValue=(unsigned long long)object|1;}
 Callable_14007BF60& operator=(Callable_14007BF60&&);
};
inline bool Fits_14007BF60(const Info_14007BF60& info){return info.size<=40 && info.alignment<=8;}
__forceinline void* Allocate_14007BF60(unsigned long long size){return sub_0000000140B3AC60()->Allocate(size,16);}
// Moves a type-erased callable, selecting inline relocation or owned-pointer transfer from its metadata.
// 0x000000014007BF60
Callable_14007BF60& Callable_14007BF60::operator=(Callable_14007BF60&& source){Clear();if(auto object=source.Get()){auto info=object->GetInfo();if(info.policy && (Fits_14007BF60(info) || !source.tag.bHeap)){const unsigned long long size=info.size;void* place=Fits_14007BF60(info)?this:Allocate_14007BF60(size);if(place!=this)Set(place);object->MoveTo(place);source.Clear();}else {Set(source.Get());source.tag.nValue=1;}}return *this;}
