// 0x00000001408DC270  when the flag at +0x6B5 is set and 0x14120A120(1) reports 0, clears the flag; then calls on
// (a call D2RLoader redirected to D2RCore; its original target is unknown)
// D2R-only (widget UI).

struct sub_00000001408DC270_Object
{
    char _unk0x000[0x6B5];
    bool bPending;                                     // +0x6B5
};

int sub_000000014120A120(int nArg);   // 0x000000014120A120
void sub_00000001408DC29F_Unknown(sub_00000001408DC270_Object* pObject);

// 0x00000001408DC270
void sub_00000001408DC270(sub_00000001408DC270_Object* pObject)
{
    if (pObject->bPending)
    {
        const int nResult = sub_000000014120A120(1);
        if (nResult == 0)
        {
            pObject->bPending = (bool)nResult;
        }
    }
    sub_00000001408DC29F_Unknown(pObject);
}
