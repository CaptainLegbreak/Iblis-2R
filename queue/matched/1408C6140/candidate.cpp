struct Obj_1408C6140 { char pad[0x10]; unsigned int nTicks; };

// 0x00000001408C6140
bool sub_00000001408C6140(Obj_1408C6140* pThis)
{
    return pThis->nTicks++ <= 600;
}
