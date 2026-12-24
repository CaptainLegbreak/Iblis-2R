struct IAllocator_1410D83C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_1410D83C0
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator_1410D83C0 g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator_1410D83C0* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator_1410D83C0* GetAllocator_1410D83C0()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator_1410D83C0*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

extern const char g_00000001416459C8[];   // 0x00000001416459C8
extern const char g_0000000141645A60[];   // 0x0000000141645A60
void sub_00000001402DD0C0(void* pMember);   // 0x1402DD0C0

struct Object_1410D83C0
{
    char aBase[0x78];
};

struct Subobject_1410D83C0
{
    char aPad[0x78];
};

// 0x00000001410D83C0
void* sub_00000001410D83C0(Subobject_1410D83C0* pThis, unsigned int nFlags)
{
    char* pBase = reinterpret_cast<char*>(pThis) - sizeof(Object_1410D83C0);
    sub_00000001402DD0C0(pBase + 0x10);
    const void* pVtbl = *reinterpret_cast<const void* const*>(pBase);
    int nOffset = *reinterpret_cast<const int*>(reinterpret_cast<const char*>(pVtbl) + 4);
    *reinterpret_cast<const char**>(pBase + nOffset) = g_00000001416459C8;
    *reinterpret_cast<const char**>(pThis) = g_0000000141645A60;
    if (nFlags & 1)
    {
        if (pBase)
            GetAllocator_1410D83C0()->Free(pBase);
    }
    return pBase;
}
