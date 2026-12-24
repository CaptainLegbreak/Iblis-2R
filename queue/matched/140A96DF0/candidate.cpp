struct sub_0000000140A96DF0_Hdr { char pad[8]; short sInfo; char pad2[2]; int nCount; };
struct sub_0000000140A96DF0_Ref { char pad[8]; int nCount; };
struct sub_0000000140A96DF0_Obj { sub_0000000140A96DF0_Hdr* pHdr; sub_0000000140A96DF0_Ref* pRef; char pad[8]; void* pExtra; };

// 0x0000000140A96DF0
bool sub_0000000140A96DF0(sub_0000000140A96DF0_Obj* pThis)
{
    if (pThis->pExtra == 0)
    {
        short sInfo = pThis->pHdr->sInfo;
        int nCount = sInfo >= 0 ? sInfo >> 5 : pThis->pHdr->nCount;
        if (pThis->pRef->nCount == nCount)
            return true;
    }
    return false;
}
