// Releases the handle through 0x1412D3584 unless it is -1 (invalid), and returns 0.

void sub_00000001412D3584(long long nHandle);   // 0x00000001412D3584

// 0x00000001415E2890
int sub_00000001415E2890(long long nHandle)
{
    if (nHandle != -1)
    {
        sub_00000001412D3584(nHandle);
    }
    return 0;
}
