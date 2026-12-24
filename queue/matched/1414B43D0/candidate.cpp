int sub_00000001414B7410(void* pObject);   // 0x00000001414B7410
struct Stream_1414B23B0;
void sub_00000001414B23B0(Stream_1414B23B0* pStream);   // 0x00000001414B23B0
void sub_00000001414B7440();   // 0x00000001414B7440

// 0x00000001414B43D0
void sub_00000001414B43D0(void* pObject)
{
    if (sub_00000001414B7410(pObject))
    {
        return;
    }

    if (pObject)
    {
        sub_00000001414B23B0((Stream_1414B23B0*)pObject);
    }

    sub_00000001414B7440();
}
