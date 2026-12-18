// 0x00000001414FC980  unless 0x140846210's flag is set, runs 0x1414FC7D0; then 0x1414FC9B0 and a call D2RLoader redirected
// D2R-only (widget UI). The last call's original target is unknown (D2RLoader sends it to D2RCore).

struct sub_00000001414FC980_Object;

bool sub_0000000140846210();   // 0x0000000140846210
void sub_00000001414FC7D0(sub_00000001414FC980_Object* pObject);   // 0x00000001414FC7D0
void sub_00000001414FC9B0(sub_00000001414FC980_Object* pObject);   // 0x00000001414FC9B0
void sub_00000001414FC9AB_Unknown(sub_00000001414FC980_Object* pObject);

// 0x00000001414FC980
void sub_00000001414FC980(sub_00000001414FC980_Object* pObject)
{
    if (!sub_0000000140846210())
    {
        sub_00000001414FC7D0(pObject);
    }
    sub_00000001414FC9B0(pObject);
    sub_00000001414FC9AB_Unknown(pObject);
}
