struct Obj_1409379B0 { char pad[0x10]; unsigned int nTicks; };

// 0x00000001409379B0
bool sub_00000001409379B0(Obj_1409379B0* pThis)
{
    return pThis->nTicks++ <= 600;
}
