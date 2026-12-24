// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1411F79B0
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* CreateOptions_default_instance_;   // 0x0000000141D210C0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateOptions_reflection_;   // 0x0000000141E78740
extern Deletable_00000001406A4420* g_0000000141D210D8;   // 0x0000000141D210D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* StateOptions_reflection_;   // 0x0000000141E78700
extern Deletable_00000001406A4420* g_0000000141D21100;   // 0x0000000141D21100
extern const ::google::protobuf::internal::GeneratedMessageReflection* RestoreOptions_reflection_;   // 0x0000000141E78770
extern void* g_0000000141D210F8;   // 0x0000000141D210F8
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionId_reflection_;   // 0x0000000141E786E8
extern void* g_0000000141D210B8;   // 0x0000000141D210B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BillingState_reflection_;   // 0x0000000141E78748
extern Deletable_00000001406A4420* g_0000000141D210E8;   // 0x0000000141D210E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionConstraint_reflection_;   // 0x0000000141E786D8
extern void* g_0000000141D21108;   // 0x0000000141D21108
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionState_reflection_;   // 0x0000000141E78720
extern Deletable_00000001406A4420* g_0000000141D210D0;   // 0x0000000141D210D0
extern void* g_0000000141E786E0;   // 0x0000000141E786E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BenefactorId_reflection_;   // 0x0000000141E78768
extern void* g_0000000141D210E0;   // 0x0000000141D210E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BenefactorState_reflection_;   // 0x0000000141E78778
extern Deletable_00000001406A4420* g_0000000141D210C8;   // 0x0000000141D210C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionVariables_reflection_;   // 0x0000000141E78708
extern Deletable_00000001406A4420* SessionKey_default_instance_;   // 0x0000000141D210F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionKey_reflection_;   // 0x0000000141E78780

// 0x00000001411F79B0
void sub_00000001411F79B0()
{
    if ((void*)CreateOptions_default_instance_)
        ((Deletable_1411F79B0*)((void*)CreateOptions_default_instance_))->DeletingDestructor(1);
    if ((void*)CreateOptions_reflection_)
        ((Deletable_1411F79B0*)((void*)CreateOptions_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D210D8)
        ((Deletable_1411F79B0*)((void*)g_0000000141D210D8))->DeletingDestructor(1);
    if ((void*)StateOptions_reflection_)
        ((Deletable_1411F79B0*)((void*)StateOptions_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D21100)
        ((Deletable_1411F79B0*)((void*)g_0000000141D21100))->DeletingDestructor(1);
    if ((void*)RestoreOptions_reflection_)
        ((Deletable_1411F79B0*)((void*)RestoreOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D210F8)
        ((Deletable_1411F79B0*)g_0000000141D210F8)->DeletingDestructor(1);
    if ((void*)SessionId_reflection_)
        ((Deletable_1411F79B0*)((void*)SessionId_reflection_))->DeletingDestructor(1);
    if (g_0000000141D210B8)
        ((Deletable_1411F79B0*)g_0000000141D210B8)->DeletingDestructor(1);
    if ((void*)BillingState_reflection_)
        ((Deletable_1411F79B0*)((void*)BillingState_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D210E8)
        ((Deletable_1411F79B0*)((void*)g_0000000141D210E8))->DeletingDestructor(1);
    if ((void*)SessionConstraint_reflection_)
        ((Deletable_1411F79B0*)((void*)SessionConstraint_reflection_))->DeletingDestructor(1);
    if (g_0000000141D21108)
        ((Deletable_1411F79B0*)g_0000000141D21108)->DeletingDestructor(1);
    if ((void*)SessionState_reflection_)
        ((Deletable_1411F79B0*)((void*)SessionState_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D210D0)
        ((Deletable_1411F79B0*)((void*)g_0000000141D210D0))->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E786E0)
            pAllocator->Free(g_0000000141E786E0);
    }
    if ((void*)BenefactorId_reflection_)
        ((Deletable_1411F79B0*)((void*)BenefactorId_reflection_))->DeletingDestructor(1);
    if (g_0000000141D210E0)
        ((Deletable_1411F79B0*)g_0000000141D210E0)->DeletingDestructor(1);
    if ((void*)BenefactorState_reflection_)
        ((Deletable_1411F79B0*)((void*)BenefactorState_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D210C8)
        ((Deletable_1411F79B0*)((void*)g_0000000141D210C8))->DeletingDestructor(1);
    if ((void*)SessionVariables_reflection_)
        ((Deletable_1411F79B0*)((void*)SessionVariables_reflection_))->DeletingDestructor(1);
    if ((void*)SessionKey_default_instance_)
        ((Deletable_1411F79B0*)((void*)SessionKey_default_instance_))->DeletingDestructor(1);
    if ((void*)SessionKey_reflection_)
        ((Deletable_1411F79B0*)((void*)SessionKey_reflection_))->DeletingDestructor(1);
}
