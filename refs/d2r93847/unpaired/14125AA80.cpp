// Through the hook table 0x1435B1E50 when one is installed (its function at +0x80, tail call), else the member at
// +0x10 of the object.

struct sub_000000014125AA80_Object
{
    char _unk0x00[0x10];
    char tMember;                                    // +0x10
};

struct sub_000000014125AA80_Hooks
{
    char _unk0x00[0x80];
    void* (*pfGet)(sub_000000014125AA80_Object* pObject);   // +0x80
};

extern sub_000000014125AA80_Hooks* g_00000001435B1E50;   // 0x00000001435B1E50

// 0x000000014125AA80
void* sub_000000014125AA80(sub_000000014125AA80_Object* pObject)
{
    if (g_00000001435B1E50)
    {
        void* (*pfGet)(sub_000000014125AA80_Object* pObject) = g_00000001435B1E50->pfGet;
        return pfGet(pObject);
    }
    return &pObject->tMember;
}
