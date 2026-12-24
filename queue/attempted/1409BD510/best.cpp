// Best-effort source: twin of 0x1409BFC70, 397 bytes, same calls
// (0x1409ABE20, __security_check_cookie) with one extra size probe
// (mov rax,[rcx+8]; mov rax,[rax+0x68]) and a different virtual dispatch order.
struct Obj_1409BD510
{
    char pad0[8];
    void* f_08;
    char pad1[0xd0];
    void* f_e0;
    void* f_e8;
    char pad2[0xf0];
    void* f_f8;
    char pad3[8];
    unsigned long long f_110;
    char pad4[0xb8];
    unsigned long long f_c0;
};
struct Ctx_1409ABE20 { char pad[0x100]; };
void sub_00000001409ABE20(Ctx_1409ABE20* pCtx, void* pRecord);   // 0x00000001409ABE20

// 0x00000001409BD510
void sub_00000001409BD510(Obj_1409BD510* pThis, int nIndex, int nRow, int nField, int nCount, int nSlot, void* pRecords)
{
    void* entry = (char*)pThis->f_e8 + (long long)nIndex * 0x18;
    unsigned char kind = *(unsigned char*)((char*)entry + nRow * 0x10);
    if (kind < 7)
    {
        int off = kind * 0xe + *(int*)((char*)entry + nRow * 0x10 + 4) + nField;
        char* base = (char*)pThis->f_110 + (long long)(off * *(int*)((char*)pThis->f_e0 + 0xf8));
        char* dstBase = (char*)pThis->f_f8 + (long long)((*(int*)((char*)entry + nRow * 0x10 + 8) +
                        *(int*)((char*)entry + nRow * 0x10 + 0x10) + nField) * 8);
        for (int i = 0; i < nCount; ++i)
        {
            void* rec = (char*)pRecords + i * 0x18;
            *(void**)((char*)dstBase + i * 8) = (void*)base;
            base += 0xe;
        }
        pThis->f_c0 |= 1ull << nIndex;
    }
    for (int i = 0; i < nCount; ++i)
    {
        char* rec = (char*)pRecords + i * 0x18 + 8;
        void* pCtx = *(void**)(*(char**)((char*)pRecords + i * 0x18) + 0x60);
        if (pCtx && *(void**)((char*)pCtx + 8))
            sub_00000001409ABE20(*(Ctx_1409ABE20**)((char*)pThis + 0x38), rec);
    }
}
