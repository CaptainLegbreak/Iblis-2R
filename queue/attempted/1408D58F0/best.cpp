struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_140855A40;
void sub_0000000140855A40(Object_140855A40*); // 0x0000000140855A40
extern void** g_0000000141D0CEA0; // 0x0000000141D0CEA0
struct Buffer{void*data;unsigned long long size;long long capacity;};struct Owner{unsigned long long a,b;Buffer first,second;};
template<class T> inline void DeleteOwner(T* const&memory){auto allocator=GetAllocator();if(memory)allocator->Free(memory);}
// Non-original physical owner/member cleanup view, actual default/static allocators and return-this deletion convention.
// 0x00000001408D58F0
Owner* sub_00000001408D58F0(Owner*self){sub_0000000140855A40(reinterpret_cast<Object_140855A40*>(reinterpret_cast<char*>(self)+0x48));if(self->second.capacity>=0){auto data=self->second.data;sub_0000000140BB4BD0()->Free(data);self->second.data=nullptr;}if(self->first.capacity>=0){auto data=self->first.data;if(data){using Free=void(*)(void*,void*);reinterpret_cast<Free>(g_0000000141D0CEA0[4])(&g_0000000141D0CEA0,data);}self->first.data=nullptr;}DeleteOwner(self);return self;}


