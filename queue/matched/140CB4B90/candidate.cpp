// Per-frame update: runs the pending step when the global switch is on and nothing is queued, then updates the attached view.
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Object_140CB4C00;
void sub_0000000140CB4C00(Object_140CB4C00* pObject);   // 0x0000000140CB4C00
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

struct sub_0000000140CB4B90_Object
{
    char unk0x000[0x598];   // +0x000
    void* pView;            // +0x598
    char unk0x5A0[0x318];   // +0x5A0
    int nQueued;            // +0x8B8
};

// 0x0000000140CB4B90
void sub_0000000140CB4B90(sub_0000000140CB4B90_Object* pObject)
{
    if (g_0000000141EBE4B7 && !pObject->nQueued)
        sub_0000000140CB4C00((Object_140CB4C00*)pObject);
    if (pObject->pView)
        sub_000000014067FF80((Owner_67FF80*)pObject->pView);
}
