// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_14121B7D0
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
extern Deletable_00000001406A4420* g_0000000141D21250;   // 0x0000000141D21250
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionOptions_reflection_;   // 0x0000000141E78A48
extern void* g_0000000141D21248;   // 0x0000000141D21248
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionState_reflection_;   // 0x0000000141E78A08
extern void* g_0000000141D21240;   // 0x0000000141D21240
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionIdentifier_reflection_;   // 0x0000000141E789F0
extern void* g_0000000141D21230;   // 0x0000000141D21230
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionInfo_reflection_;   // 0x0000000141E789E8
extern Deletable_00000001406A4420* g_0000000141D21238;   // 0x0000000141D21238
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionLocation_reflection_;   // 0x0000000141E78A10
extern Deletable_00000001406A4420* g_0000000141D21228;   // 0x0000000141D21228
extern void* g_0000000141E78A28;   // 0x0000000141E78A28
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrId_reflection_;   // 0x0000000141E78A38

// 0x000000014121B7D0
void sub_000000014121B7D0()
{
    if ((void*)g_0000000141D21250)
        ((Deletable_14121B7D0*)((void*)g_0000000141D21250))->DeletingDestructor(1);
    if ((void*)SessionOptions_reflection_)
        ((Deletable_14121B7D0*)((void*)SessionOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D21248)
        ((Deletable_14121B7D0*)g_0000000141D21248)->DeletingDestructor(1);
    if ((void*)SessionState_reflection_)
        ((Deletable_14121B7D0*)((void*)SessionState_reflection_))->DeletingDestructor(1);
    if (g_0000000141D21240)
        ((Deletable_14121B7D0*)g_0000000141D21240)->DeletingDestructor(1);
    if ((void*)SessionIdentifier_reflection_)
        ((Deletable_14121B7D0*)((void*)SessionIdentifier_reflection_))->DeletingDestructor(1);
    if (g_0000000141D21230)
        ((Deletable_14121B7D0*)g_0000000141D21230)->DeletingDestructor(1);
    if ((void*)GameSessionInfo_reflection_)
        ((Deletable_14121B7D0*)((void*)GameSessionInfo_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D21238)
        ((Deletable_14121B7D0*)((void*)g_0000000141D21238))->DeletingDestructor(1);
    if ((void*)GameSessionLocation_reflection_)
        ((Deletable_14121B7D0*)((void*)GameSessionLocation_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D21228)
        ((Deletable_14121B7D0*)((void*)g_0000000141D21228))->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E78A28)
            pAllocator->Free(g_0000000141E78A28);
    }
    if ((void*)IgrId_reflection_)
        ((Deletable_14121B7D0*)((void*)IgrId_reflection_))->DeletingDestructor(1);
}
