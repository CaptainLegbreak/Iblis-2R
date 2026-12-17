struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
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
struct Buffer_1411018B0{void*data;unsigned long long count;long long capacity;~Buffer_1411018B0(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);data=0;}}};
struct String_1411018B0{void*data;unsigned long long count;long long capacity;char buffer[16];~String_1411018B0(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}}};
inline void Delete_1411018B0(void*p){auto a=GetAllocator();if(p)a->Free(p);}
struct Object_1411018B0{void*vtbl;String_1411018B0 text;Buffer_1411018B0*inner;~Object_1411018B0(){auto p=inner;if(p){p->~Buffer_1411018B0();Delete_1411018B0(p);}}};
// non-original: inferred string/owned-buffer member destructor layout.
// 0x1411018B0
Object_1411018B0*sub_00000001411018B0(Object_1411018B0*p){p->~Object_1411018B0();return p;}
