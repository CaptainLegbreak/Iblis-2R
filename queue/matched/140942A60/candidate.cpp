struct Obj_140942A60 { char pad[0x38]; long long nPos; };

// 0x0000000140942A60
bool sub_0000000140942A60(Obj_140942A60* pThis, long long nOffset, int nOrigin)
{
    if (nOrigin == 1)
        pThis->nPos += nOffset;
    else
        pThis->nPos = nOffset;
    return true;
}
