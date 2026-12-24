struct Obj_140AAAE60 { void* vtbl; void* pHandle; char pad[0x28]; bool bDone; };

// 0x0000000140AAAE60
bool sub_0000000140AAAE60(const Obj_140AAAE60* pThis)
{
    return !pThis->pHandle || pThis->bDone;
}
