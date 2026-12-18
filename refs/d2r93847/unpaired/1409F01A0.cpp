// Fog Steam platform services: 0 when 0x1409F8450 succeeds, else 0x0E.

bool sub_00000001409F8450();   // 0x00000001409F8450

// 0x00000001409F01A0
int sub_00000001409F01A0()
{
    return sub_00000001409F8450() ? 0 : 0x0E;
}
