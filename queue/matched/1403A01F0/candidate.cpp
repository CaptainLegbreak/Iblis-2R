int sub_000000014039FEB0(void* p1, void* p2, void* p3);   // 0x000000014039FEB0

// 0x00000001403A01F0
int sub_00000001403A01F0(void* p1, void* p2, void* p3)
{
    if (!p3)
    {
        return sub_000000014039FEB0(p1, p2, p3);
    }
    return 0;
}
