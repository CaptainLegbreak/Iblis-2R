void sub_0000000141A661A0(void* pObject);   // 0x0000000141A661A0
void sub_00000001410FFE40(void** ppObject);   // 0x00000001410FFE40

// 0x000000014114DD20
void sub_000000014114DD20(void** ppObject)
{
    if (ppObject)
    {
        if (*ppObject)
        {
            sub_0000000141A661A0(*ppObject);
        }

        sub_00000001410FFE40(ppObject);
    }
}
