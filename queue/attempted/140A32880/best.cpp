// Best-effort source: component/sub-record update loop that calls a virtual
// slot 0x88 on the handler and then destroys the temporary records.
struct Obj_140A32880
{
    char pad0[8];
    void* f_08;                 // 0x08
    char pad1[0xd0];
    void* f_e0;                 // 0xe0
    void* f_e8;                 // 0xe8
    char pad2[0xf0];
    void* f_f8;                 // 0xf8
    char pad3[8];
    unsigned long long f_110;   // 0x110
    char pad4[0xb8];
    unsigned long long f_c0;    // 0xc0 (bit mask)
};
struct Handler_140A32880 { char pad[0x70]; void* f_68; };
struct Ctx_140A1EA30 { char pad[0x100]; };
void sub_0000000140A1EA30(Ctx_140A1EA30* pCtx, void* pRecord);   // 0x0000000140A1EA30

// 0x0000000140A32880
void sub_0000000140A32880(Obj_140A32880* pThis, int nIndex, int nRow, int nField, int nCount, int nSlot, void* pRecords)
{
    Handler_140A32880* h = *(Handler_140A32880**)pThis->f_08;
    void* entry = (char*)pThis->f_e8 + (long long)nIndex * 0x18;
    unsigned char kind = *(unsigned char*)((char*)entry + nRow * 0x10);
    if (kind < 7)
    {
        int nRecSize = *(int*)((char*)h->f_68 + 0xf8);
        int off = kind * 0xe + *(int*)((char*)entry + nRow * 0x10 + 4) + nField;
        char* base = (char*)pThis->f_110 + (long long)(off * nRecSize);
        char* dstBase = (char*)pThis->f_f8 + (long long)((*(int*)((char*)entry + nRow * 0x10 + 8) +
                        *(int*)((char*)entry + nRow * 0x10 + 0x10) + nField) * 8);
        for (int i = 0; i < nCount; ++i)
        {
            void* rec = (char*)pRecords + i * 0x18;
            void* vfn = *(void**)(*(void**)h->f_68);
            ((void(*)(void*, void*, void*, void*))(*(void***)vfn)[0x88 / 8])(h->f_68, (char*)rec + 8, base, (void*)rec);
            *(void**)((char*)dstBase + i * 8) = (void*)base;
            base += nRecSize;
        }
        pThis->f_c0 |= 1ull << nIndex;
    }
    for (int i = 0; i < nCount; ++i)
    {
        char* rec = (char*)pRecords + i * 0x18 + 8;
        void* pCtx = *(void**)(*(char**)((char*)pRecords + i * 0x18) + 0x60);
        if (pCtx && *(void**)((char*)pCtx + 8))
            sub_0000000140A1EA30(*(Ctx_140A1EA30**)((char*)pThis + 0x38), rec);
    }
}
