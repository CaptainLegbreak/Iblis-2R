// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Deletable_14141C5A0
{
    virtual ~Deletable_14141C5A0();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_14141C5A0
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Deletable_14141C5A0* g_0000000141E109F0;   // 0x0000000141E109F0
extern Deletable_14141C5A0* g_0000000141F68428;   // 0x0000000141F68428
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_14141C5A0* g_0000000141E109E8;   // 0x0000000141E109E8
extern Plain_14141C5A0* g_0000000141F68420;   // 0x0000000141F68420
extern Deletable_14141C5A0* g_0000000141F68410;   // 0x0000000141F68410
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_14141C5A0* g_0000000141E109F8;   // 0x0000000141E109F8
extern Deletable_14141C5A0* g_0000000141F68418;   // 0x0000000141F68418
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x000000014141C5A0
void sub_000000014141C5A0()
{
    delete g_0000000141E109F0;
    delete g_0000000141F68428;
    delete g_0000000141E109E8;
    delete g_0000000141F68420;
    delete g_0000000141F68410;
    delete g_0000000141E109F8;
    delete g_0000000141F68418;
}
