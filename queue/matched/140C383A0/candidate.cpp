// Per-frame update: runs the pending step when the global switch is on and nothing is queued, then updates the attached view.
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Object_140C38410;
void sub_0000000140C38410(Object_140C38410* pObject);   // 0x0000000140C38410
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

struct sub_0000000140C383A0_Object
{
    char unk0x000[0x598];   // +0x000
    void* pView;            // +0x598
    char unk0x5A0[0x318];   // +0x5A0
    int nQueued;            // +0x8B8
};

// 0x0000000140C383A0
void sub_0000000140C383A0(sub_0000000140C383A0_Object* pObject)
{
    if (g_0000000141DCF25F && !pObject->nQueued)
        sub_0000000140C38410((Object_140C38410*)pObject);
    if (pObject->pView)
        sub_00000001406105E0((Owner_67FF80*)pObject->pView);
}
