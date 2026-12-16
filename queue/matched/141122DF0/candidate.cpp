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

struct sub_0000000141121790_Obj
{
    char pad0[0x98];
};

void sub_0000000141121790(sub_0000000141121790_Obj* pThis);   // 0x0000000141121790
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Metadata_141122DF0
{
    char aData[0x8];
};

struct Holder_141122DF0
{
    char unk0x00[0x10];
    sub_0000000141121790_Obj tInner;
    const void* pMemberVtbl;
    Metadata_141122DF0 tMetadata;
};

// 0x0000000141122DF0
Holder_141122DF0* sub_0000000141122DF0(Holder_141122DF0* pObject, unsigned int nFlags)
{
    // non-original: write vtable through metadata pointer so MSVC keeps the null check before Free and matches the prologue.
    Metadata_141122DF0* pMetadata = &pObject->tMetadata;
    reinterpret_cast<const void**>(pMetadata)[-1] = g_00000001417CBD98;
    sub_0000000140A7CCF0(pMetadata);
    reinterpret_cast<const void**>(pMetadata)[-1] = g_000000014176C5F0;
    sub_0000000141121790(&pObject->tInner);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
        {
            pAllocator->Free(pObject);
        }
    }
    return pObject;
}
