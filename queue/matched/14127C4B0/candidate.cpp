// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_14127C4B0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_0000000140714120;
extern Deletable_0000000140714120* CreateOptions_default_instance_;   // 0x0000000141E102E8
extern void* CreateOptions_reflection_;   // 0x0000000141F679B0
extern Deletable_0000000140714120* g_0000000141E10300;   // 0x0000000141E10300
extern void* StateOptions_reflection_;   // 0x0000000141F67970
extern Deletable_0000000140714120* g_0000000141E10320;   // 0x0000000141E10320
extern void* RestoreOptions_reflection_;   // 0x0000000141F679E0
extern void* g_0000000141E10310;   // 0x0000000141E10310
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* SessionId_reflection_;   // 0x0000000141F67958
extern void* g_0000000141E102E0;   // 0x0000000141E102E0
extern void* BillingState_reflection_;   // 0x0000000141F679B8
extern Deletable_0000000140714120* g_0000000141E10330;   // 0x0000000141E10330
extern void* SessionConstraint_reflection_;   // 0x0000000141F67948
extern void* g_0000000141E10318;   // 0x0000000141E10318
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* SessionState_reflection_;   // 0x0000000141F67990
extern Deletable_0000000140714120* g_0000000141E102F8;   // 0x0000000141E102F8
extern void* g_0000000141F67950;   // 0x0000000141F67950
extern void* BenefactorId_reflection_;   // 0x0000000141F679D8
extern void* g_0000000141E10328;   // 0x0000000141E10328
extern void* BenefactorState_reflection_;   // 0x0000000141F679E8
extern Deletable_0000000140714120* g_0000000141E102F0;   // 0x0000000141E102F0
extern void* SessionVariables_reflection_;   // 0x0000000141F67978
extern Deletable_0000000140714120* SessionKey_default_instance_;   // 0x0000000141E10308
extern void* SessionKey_reflection_;   // 0x0000000141F679F0

// 0x000000014127C4B0
void sub_000000014127C4B0()
{
    if ((void*)CreateOptions_default_instance_)
        ((Deletable_14127C4B0*)((void*)CreateOptions_default_instance_))->DeletingDestructor(1);
    if (CreateOptions_reflection_)
        ((Deletable_14127C4B0*)CreateOptions_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E10300)
        ((Deletable_14127C4B0*)((void*)g_0000000141E10300))->DeletingDestructor(1);
    if (StateOptions_reflection_)
        ((Deletable_14127C4B0*)StateOptions_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E10320)
        ((Deletable_14127C4B0*)((void*)g_0000000141E10320))->DeletingDestructor(1);
    if (RestoreOptions_reflection_)
        ((Deletable_14127C4B0*)RestoreOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E10310)
        ((Deletable_14127C4B0*)g_0000000141E10310)->DeletingDestructor(1);
    if (SessionId_reflection_)
        ((Deletable_14127C4B0*)SessionId_reflection_)->DeletingDestructor(1);
    if (g_0000000141E102E0)
        ((Deletable_14127C4B0*)g_0000000141E102E0)->DeletingDestructor(1);
    if (BillingState_reflection_)
        ((Deletable_14127C4B0*)BillingState_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E10330)
        ((Deletable_14127C4B0*)((void*)g_0000000141E10330))->DeletingDestructor(1);
    if (SessionConstraint_reflection_)
        ((Deletable_14127C4B0*)SessionConstraint_reflection_)->DeletingDestructor(1);
    if (g_0000000141E10318)
        ((Deletable_14127C4B0*)g_0000000141E10318)->DeletingDestructor(1);
    if (SessionState_reflection_)
        ((Deletable_14127C4B0*)SessionState_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E102F8)
        ((Deletable_14127C4B0*)((void*)g_0000000141E102F8))->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F67950)
            pAllocator->Free(g_0000000141F67950);
    }
    if (BenefactorId_reflection_)
        ((Deletable_14127C4B0*)BenefactorId_reflection_)->DeletingDestructor(1);
    if (g_0000000141E10328)
        ((Deletable_14127C4B0*)g_0000000141E10328)->DeletingDestructor(1);
    if (BenefactorState_reflection_)
        ((Deletable_14127C4B0*)BenefactorState_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E102F0)
        ((Deletable_14127C4B0*)((void*)g_0000000141E102F0))->DeletingDestructor(1);
    if (SessionVariables_reflection_)
        ((Deletable_14127C4B0*)SessionVariables_reflection_)->DeletingDestructor(1);
    if ((void*)SessionKey_default_instance_)
        ((Deletable_14127C4B0*)((void*)SessionKey_default_instance_))->DeletingDestructor(1);
    if (SessionKey_reflection_)
        ((Deletable_14127C4B0*)SessionKey_reflection_)->DeletingDestructor(1);
}
