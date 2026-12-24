struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

[[noreturn]] void sub_0000000140751550(); // 0x0000000140751550
extern "C" [[noreturn]] void _invalid_parameter_noinfo_noreturn();
inline void* Allocate_140752F30(unsigned long long n) { IAllocator* p=GetAllocator(); if(!n)n=1; return p->Allocate(n,16); }
// Standard vector allocation with manual32-byte alignment for large allocations.
// 0x0000000140752F30
void* sub_0000000140752F30(unsigned long long nBytes) {
 if(nBytes>=0x1000) {
  unsigned long long nAlloc=nBytes+0x27;
  if(nAlloc>nBytes) {
  void* p=Allocate_140752F30(nAlloc);
  if(!p) _invalid_parameter_noinfo_noreturn();
  void* aligned=(void*)(((unsigned long long)p+0x27)&~31ull);
  ((void**)aligned)[-1]=p;return aligned;
  }
  sub_0000000140751550();
 }
 if(nBytes) return Allocate_140752F30(nBytes);
 return nullptr;
}
