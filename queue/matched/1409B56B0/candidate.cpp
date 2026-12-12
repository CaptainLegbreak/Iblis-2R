struct Obj_1409B56B0 { char pad[0x38]; long long nPos; };

// 0x00000001409B56B0
bool sub_00000001409B56B0(Obj_1409B56B0* pThis, long long nOffset, int nOrigin)
{
    if (nOrigin == 1)
        pThis->nPos += nOffset;
    else
        pThis->nPos = nOffset;
    return true;
}
