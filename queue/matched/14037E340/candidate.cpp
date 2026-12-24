struct Meta_14037E340 { unsigned long long nTagged; };

// 0x000000014037E340
bool sub_000000014037E340(const Meta_14037E340* pMeta)
{
    const void* pResult = pMeta;
    // non-original: byte view of the tag bit; the original tests the low byte, then reloads the qword
    if (*reinterpret_cast<const unsigned char*>(pMeta) & 1)
        pResult = (const void*)(pMeta->nTagged & ~1ull);
    return pResult != nullptr;
}
