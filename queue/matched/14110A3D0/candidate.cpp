// Destructor: destroys the held callback, the third message, the second message (deleting its owned submessage
// unless it is the default instance) and the first message.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_14110A3D0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Callback_14110A3D0
{
    Tagged14005F1C0 tTagged;                // 0x00

    __forceinline ~Callback_14110A3D0()
    {
        Held_14110A3D0* pHeld = tTagged.bHeap ? (Held_14110A3D0*)(tTagged.nValue & ~1ull) : (Held_14110A3D0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Message_14119DD40
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    void* pOwned;                           // 0x18
    void* pBuffer;                          // 0x20
};
void sub_000000014119DD40(Message_14119DD40* pMessage);   // 0x000000014119DD40

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
// iblis: differs this unit declares it on its own view of the same types
extern const char g_00000001417CE390[];   // 0x00000001417CE390
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Owned_0000000140C18100
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message_0000000140C18100
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140C18100* pOwned;         // 0x18
    char unk0x20[0x28 - 0x20];

    __forceinline ~Message_0000000140C18100();
};
static Message_0000000140C18100* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed

__forceinline Message_0000000140C18100::~Message_0000000140C18100()
{
    pVtbl = g_00000001417CE390;
    if (this != g_0000000141E0F9B8 && pOwned) pOwned->DeletingDestructor(1);
    sub_0000000140A7CCF0(&aMembers[0x0]);
    pVtbl = g_000000014176C5F0;
}

// A generated message with no owned fields.
struct Message_14110A3D0
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    char unk0x18[0x28 - 0x18];

    __forceinline ~Message_14110A3D0()
    {
        pVtbl = (const char*)g_00000001417CBF80;
        sub_0000000140A7CCF0(&aMembers[0x0]);
        pVtbl = g_000000014176C5F0;
    }
};

struct ThirdMessage_14110A3D0
{
    Message_14119DD40 tMessage;             // 0x00
    char unk0x28[0x38 - 0x28];

    __forceinline ~ThirdMessage_14110A3D0() { sub_000000014119DD40(&tMessage); }
};

struct Object_14110A3D0
{
    char unk0x00[0x08];
    Message_14110A3D0 tFirst;               // 0x08
    Message_0000000140C18100 tSecond;       // 0x30
    ThirdMessage_14110A3D0 tThird;          // 0x58
    Callback_14110A3D0 tCallback;           // 0x90

    ~Object_14110A3D0();
};

// 0x000000014110A3D0
Object_14110A3D0::~Object_14110A3D0()
{
}
