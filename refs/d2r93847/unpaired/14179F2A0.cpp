// D2BGS notifications: passes what 0x1417BADE0 returns for the object to 0x1418D51C0 (tail call).

int sub_00000001417BADE0(void* pObject);   // 0x00000001417BADE0
void sub_00000001418D51C0(int nValue);   // 0x00000001418D51C0

// 0x000000014179F2A0
void sub_000000014179F2A0(void* pObject)
{
    sub_00000001418D51C0(sub_00000001417BADE0(pObject));
}
