// Best-effort structural source for 0x140385A00 (round_twins_wide3 g151).
// Pairs with 0x140385A00: same callees, differs by one inline-copy branch.
struct Obj_140385A00
{
    char pad[8];
    void* f_08;
    char pad2[8];
    void* f_10;
    void* f_18;
    void* f_20;
    void* f_28;
    char pad3[0xf0];
};
struct Rec_140385A00 { char pad[0x100]; };
void* sub_0000000140377260(int nType);   // 0x0000000140377260
void sub_000000014028A520(void* pOut);   // 0x000000014028A520
void sub_000000014031A300(void* pOut, void* pA, void* pB, void* pC);   // 0x000000014031A300
bool sub_000000014031A990(void* pCtx, void* pMask, void* pKey, int nOne, void* pRec);   // 0x000000014031A990
bool sub_0000000140321300(void* pCtx, void* pMask, void* pOut, void* pKey, int nOne);   // 0x0000000140321300
bool sub_0000000140321BF0(void* pCtx, int zero, void* pZero, void* pRec, int nOne, void* pMask, int nFlag);   // 0x0000000140321BF0
void* sub_00000001407C0760();   // 0x00000001407C0760
void sub_00000001407C0350(int nCode, void* pRet, int nZero);   // 0x00000001407C0350
[[noreturn]] void sub_00000001415765C8(int nCode);   // 0x00000001415765C8

// 0x0000000140385A00
void sub_0000000140385A00(Obj_140385A00* pThis, void* pPos, void* pRec)
{
    int nKey = *(int*)((char*)pRec + ((long long)((char*)pPos - *(char**)pThis) >> 4) * 4);
    Rec_140385A00 r40 = {};
    *(int*)&r40 = 4;
    void* pList = *(void**)((char*)pThis->f_10);
    if (!pList)
    {
        sub_00000001407C0350(6, sub_00000001407C0760(), 0);
        sub_00000001415765C8(-1);
    }
    void* pNode = sub_0000000140377260(4);
    if (!pNode && *(void**)((char*)pNode + 0x158) == nullptr)
        pNode = nullptr;
    Rec_140385A00 r50 = {};
    sub_000000014028A520(&r50);
    Rec_140385A00 r60 = {};
    sub_000000014031A300(&r60, *(void**)((char*)pThis->f_10), *(void**)((char*)pThis->f_18), pNode);
    if (r60.pad[0])
    {
        sub_000000014031A990(*(void**)((char*)pThis->f_18), &r40, (void*)nKey, 1, &r60);
        if (sub_0000000140321300(*(void**)((char*)pThis->f_18), &r40, &r50, (void*)nKey, 1))
        {
            void* pDst = *(void**)((char*)pThis->f_20);
            long long nIndex = *(long long*)pThis->f_28;
            ((int*)pDst)[nIndex] = nKey;
            ++*(long long*)pThis->f_28;
            nKey = -1;
            return;
        }
        sub_0000000140321BF0(*(void**)((char*)pThis->f_18), 0, nullptr, &r60, 1, &r40, 0);
    }
}
