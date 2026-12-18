// Stores 0x140872870's result at +0x67C, then runs the call D2RLoader redirected to D2RCore on the object.

struct sub_000000014087B050_Object
{
    char _unk0x000[0x67C];
    bool bValue;                                     // +0x67C
};

bool sub_0000000140872870(sub_000000014087B050_Object* pObject);   // 0x0000000140872870
// D2RLoader redirected this call to D2RCore (0x143E2B83E); the original callee is unknown, so it has no marker.
void sub_0000000143E2B83E_Unknown(sub_000000014087B050_Object* pObject);

// 0x000000014087B050
void sub_000000014087B050(sub_000000014087B050_Object* pObject)
{
    pObject->bValue = sub_0000000140872870(pObject);
    sub_0000000143E2B83E_Unknown(pObject);
}
