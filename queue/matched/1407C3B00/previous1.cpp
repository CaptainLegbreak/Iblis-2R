struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

[[noreturn]] void sub_00000001407C2090(); // 0x00000001407C2090
extern "C" [[noreturn]] void _invalid_parameter_noinfo_noreturn();
inline void* Allocate_1407C3B00(unsigned long long n) { IAllocator* p=GetAllocator(); if(!n)n=1; return p->Allocate(n,16); }
// Standard vector allocation with manual32-byte alignment for large allocations.
// 0x00000001407C3B00
void* sub_00000001407C3B00(unsigned long long nBytes) {
 if(nBytes>=0x1000) {
  unsigned long long nAlloc=nBytes+0x27;
  if(nAlloc>nBytes) {
  void* p=Allocate_1407C3B00(nAlloc);
  if(!p) _invalid_parameter_noinfo_noreturn();
  void* aligned=(void*)(((unsigned long long)p+0x27)&~31ull);
  ((void**)aligned)[-1]=p;return aligned;
  }
  sub_00000001407C2090();
 }
 if(nBytes) return Allocate_1407C3B00(nBytes);
 return nullptr;
}
