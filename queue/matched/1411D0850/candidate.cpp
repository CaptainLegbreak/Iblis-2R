// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1411D0850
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

extern void* g_0000000141E0FBF8;   // 0x0000000141E0FBF8
extern void* g_0000000141F66A78;   // 0x0000000141F66A78
extern void* SendInvitationTarget_reflection_;   // 0x0000000141F66A88
extern void* g_0000000141E0FC18;   // 0x0000000141E0FC18
extern void* SendInvitationOptions_reflection_;   // 0x0000000141F66AD0
extern void* g_0000000141E0FC08;   // 0x0000000141E0FC08
extern void* AcceptInvitationOptions_reflection_;   // 0x0000000141F66B40
extern void* g_0000000141E0FC48;   // 0x0000000141E0FC48
extern void* GetFriendsOptions_reflection_;   // 0x0000000141F66AE8
extern void* g_0000000141E0FC00;   // 0x0000000141E0FC00
extern void* UserDescription_reflection_;   // 0x0000000141F66A90
struct Inner;
extern Inner* g_0000000141E0FBF0;   // 0x0000000141E0FBF0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* ReceivedInvitation_reflection_;   // 0x0000000141F66B18
extern void* g_0000000141E0FC40;   // 0x0000000141E0FC40
extern void* SentInvitation_reflection_;   // 0x0000000141F66B20
extern void* g_0000000141E0FC10;   // 0x0000000141E0FC10
extern void* RemovedInvitationAssignment_reflection_;   // 0x0000000141F66A80
extern void* g_0000000141E0FC30;   // 0x0000000141E0FC30
extern void* RemovedFriendAssignment_reflection_;   // 0x0000000141F66B10
extern void* g_0000000141E0FC38;   // 0x0000000141E0FC38
extern void* UpdateFriendStateOptions_reflection_;   // 0x0000000141F66AF8
extern void* g_0000000141E0FC50;   // 0x0000000141E0FC50
extern void* Friend_reflection_;   // 0x0000000141F66AF0
extern void* g_0000000141E0FC20;   // 0x0000000141E0FC20
extern void* FriendStateAssignment_reflection_;   // 0x0000000141F66A70
extern void* g_0000000141E0FC28;   // 0x0000000141E0FC28
extern void* FriendOfFriend_reflection_;   // 0x0000000141F66B00

// 0x00000001411D0850
void sub_00000001411D0850()
{
    if (g_0000000141E0FBF8)
        ((Deletable_1411D0850*)g_0000000141E0FBF8)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F66A78)
            pAllocator->Free(g_0000000141F66A78);
    }
    if (SendInvitationTarget_reflection_)
        ((Deletable_1411D0850*)SendInvitationTarget_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC18)
        ((Deletable_1411D0850*)g_0000000141E0FC18)->DeletingDestructor(1);
    if (SendInvitationOptions_reflection_)
        ((Deletable_1411D0850*)SendInvitationOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC08)
        ((Deletable_1411D0850*)g_0000000141E0FC08)->DeletingDestructor(1);
    if (AcceptInvitationOptions_reflection_)
        ((Deletable_1411D0850*)AcceptInvitationOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC48)
        ((Deletable_1411D0850*)g_0000000141E0FC48)->DeletingDestructor(1);
    if (GetFriendsOptions_reflection_)
        ((Deletable_1411D0850*)GetFriendsOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC00)
        ((Deletable_1411D0850*)g_0000000141E0FC00)->DeletingDestructor(1);
    if (UserDescription_reflection_)
        ((Deletable_1411D0850*)UserDescription_reflection_)->DeletingDestructor(1);
    if ((void*)g_0000000141E0FBF0)
        ((Deletable_1411D0850*)((void*)g_0000000141E0FBF0))->DeletingDestructor(1);
    if (ReceivedInvitation_reflection_)
        ((Deletable_1411D0850*)ReceivedInvitation_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC40)
        ((Deletable_1411D0850*)g_0000000141E0FC40)->DeletingDestructor(1);
    if (SentInvitation_reflection_)
        ((Deletable_1411D0850*)SentInvitation_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC10)
        ((Deletable_1411D0850*)g_0000000141E0FC10)->DeletingDestructor(1);
    if (RemovedInvitationAssignment_reflection_)
        ((Deletable_1411D0850*)RemovedInvitationAssignment_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC30)
        ((Deletable_1411D0850*)g_0000000141E0FC30)->DeletingDestructor(1);
    if (RemovedFriendAssignment_reflection_)
        ((Deletable_1411D0850*)RemovedFriendAssignment_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC38)
        ((Deletable_1411D0850*)g_0000000141E0FC38)->DeletingDestructor(1);
    if (UpdateFriendStateOptions_reflection_)
        ((Deletable_1411D0850*)UpdateFriendStateOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC50)
        ((Deletable_1411D0850*)g_0000000141E0FC50)->DeletingDestructor(1);
    if (Friend_reflection_)
        ((Deletable_1411D0850*)Friend_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC20)
        ((Deletable_1411D0850*)g_0000000141E0FC20)->DeletingDestructor(1);
    if (FriendStateAssignment_reflection_)
        ((Deletable_1411D0850*)FriendStateAssignment_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0FC28)
        ((Deletable_1411D0850*)g_0000000141E0FC28)->DeletingDestructor(1);
    if (FriendOfFriend_reflection_)
        ((Deletable_1411D0850*)FriendOfFriend_reflection_)->DeletingDestructor(1);
}
