struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
inline void FreeBuffer_140746DE0(void* p) {IAllocator* allocator=GetAllocator();if(p)allocator->Free(p);}
struct String_140746DE0 {void* pData;unsigned long long nLength;long long nCapacity;
 ~String_140746DE0() {if(nCapacity>=0){void* old=pData;sub_0000000140BB4BD0()->Free(old);}}
 static void operator delete(void* p) noexcept {FreeBuffer_140746DE0(p);}
};
struct Array_140746DE0 {String_140746DE0** ppData;int nCapacity,nCount;~Array_140746DE0();};
// Destroys all strings and releases their pointer buffer.
// 0x0000000140746DE0
Array_140746DE0::~Array_140746DE0() {for(int i=0;i<nCount;++i)delete ppData[i];FreeBuffer_140746DE0(ppData);}
