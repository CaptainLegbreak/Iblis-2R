int sub_00000001403F8460(void* p1, void* p2, void* p3);   // 0x00000001403F8460

// 0x00000001403F87A0
int sub_00000001403F87A0(void* p1, void* p2, void* p3)
{
    if (!p3)
    {
        return sub_00000001403F8460(p1, p2, p3);
    }
    return 0;
}
