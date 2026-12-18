// Passes what 0x14177F6A0 returns for the object kept at +0x08 to 0x14178B5E0 (tail call).

struct sub_00000001417BADE0_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

void* sub_000000014177F6A0(void* pTarget);   // 0x000000014177F6A0
int sub_000000014178B5E0(void* pValue);   // 0x000000014178B5E0

// 0x00000001417BADE0
int sub_00000001417BADE0(sub_00000001417BADE0_Object* pObject)
{
    return sub_000000014178B5E0(sub_000000014177F6A0(pObject->pTarget));
}
