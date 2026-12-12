struct Meta_1403C9FF0 { unsigned long long nTagged; };

// 0x00000001403C9FF0
bool sub_00000001403C9FF0(const Meta_1403C9FF0* pMeta)
{
    const void* pResult = pMeta;
    // non-original: byte view of the tag bit; the original tests the low byte, then reloads the qword
    if (*reinterpret_cast<const unsigned char*>(pMeta) & 1)
        pResult = (const void*)(pMeta->nTagged & ~1ull);
    return pResult != nullptr;
}
