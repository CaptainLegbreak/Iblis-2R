struct _RTL_SRWLOCK{void* value;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct sub_0000000140C107E0Vector;
struct MessageVector_1405E7B00
{
    void Resize(unsigned long long nNewSize);   // 0x00000001405E7B00
};
struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Slot{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Process();char gap8[0x30];unsigned status;unsigned tail;};
void sub_0000000140BFDD10(void*,Slot*); // 0x0000000140BFDD10
struct Ring{void* vptr;Slot* data;unsigned long long capacity;char gap18[0x48];unsigned long long first,last;_RTL_SRWLOCK lock;};
// Inferred ring dispatch; scalar capacity follows observed modulo use rather than an old pEnd placeholder type.
// 0x0000000140C10730
void sub_0000000140C10730(Ring* self){AcquireSRWLockExclusive(&self->lock);if(!self->capacity)((MessageVector_1405E7B00*)(reinterpret_cast<sub_0000000140C107E0Vector*>(&self->data)))->Resize(1);auto slot=self->data+self->first;auto manager=((Manager*)sub_0000000140B8B7B0());sub_0000000140BFDD10(reinterpret_cast<char*>(manager)+0x5087A8,slot);slot->status=0;slot->Process();if(self->first!=self->last){unsigned long long next=0;if(self->capacity!=1)next=(self->first+1)%self->capacity;self->first=next;}ReleaseSRWLockExclusive(&self->lock);}


