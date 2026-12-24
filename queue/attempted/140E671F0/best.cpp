typedef unsigned int uint32_t;
struct Bone_140E671F0 { char aData[16]; };

// A run of values a fixed number of bytes apart.
template <class T>
struct StridedView_140E671F0
{
    T* pData;                               // 0x00
    uint32_t nCount;                        // 0x08
    uint32_t nStride;                       // 0x0C

    __forceinline StridedView_140E671F0() {}
    __forceinline StridedView_140E671F0(T* p, uint32_t n, uint32_t s) : pData(p), nCount(n), nStride(s) {}
    __forceinline StridedView_140E671F0(const StridedView_140E671F0& t, uint32_t i, uint32_t n) : pData(&t[i]), nCount(n), nStride(t.nStride) {}
    __forceinline T& operator[](uint32_t i) const { return *(T*)((char*)pData + i * nStride); }
    __forceinline StridedView_140E671F0 Slice(uint32_t i, uint32_t n) const { return StridedView_140E671F0(&(*this)[i], n, nStride); }
};
// A run of values one after the other.
template <class T>
struct View_140E671F0
{
    T* pData;                               // 0x00
    uint32_t nCount;                        // 0x08

    __forceinline View_140E671F0() {}
    template <class C>
    __forceinline explicit View_140E671F0(const C& t) : pData(t.pData), nCount(t.nCount) {}
};

struct Remap_140E671F0
{
    char unk00[0x10];
    const uint32_t* pData;                  // 0x10
    uint32_t nCount;                        // 0x18

    __forceinline View_140E671F0<const uint32_t> View() const { return View_140E671F0<const uint32_t>(*this); }
};
struct Info_140E671F0
{
    char unk00[0x58];
    Remap_140E671F0* pRemap;                // 0x58
    char unk60[0x70 - 0x60];
    uint32_t nKind;                         // 0x70
};
struct Source_140E671F0
{
    char unk00[0x20];
    char* pData;                            // 0x20
    char unk28[0x2C - 0x28];
    uint32_t nStride;                       // 0x2C
};
struct Part_140E671F0
{
    char unk00[0x50];
    Bone_140E671F0 t50;                     // 0x50
    Bone_140E671F0 t60;                     // 0x60
    char unk70[0x98 - 0x70];
};
struct Writer_140E671F0
{
    typedef StridedView_140E671F0<char> Out;
    typedef StridedView_140E671F0<const char> In;
    typedef StridedView_140E671F0<const Bone_140E671F0> Bones;
    typedef View_140E671F0<const uint32_t> Indices;
    struct Table
    {
        void* apSlots[6];                   // 0x00
        void (*pfnWrite)(Writer_140E671F0* pThis, const Out& tOut, const In& tIn);   // 0x30
        void (*pfnWriteTyped)(Writer_140E671F0* pThis, const Out& tOut, const In& tIn, const Bones& tTypes);   // 0x38
        void (*pfnWriteMapped)(Writer_140E671F0* pThis, const Out& tOut, const In& tIn, const Bones& tBones, const Indices& tMap);   // 0x40
        void (*pfnWriteTypedMapped)(Writer_140E671F0* pThis, const Out& tOut, const In& tIn, const Bones& tTypes, const Bones& tBones, const Indices& tMap);   // 0x48
    };
    const Table* pTable;                    // 0x00
    char unk08[0x0C - 0x08];
    uint32_t nPacket;                       // 0x0C
};
struct Task_140E671F0
{
    Info_140E671F0* pInfo;                  // 0x00
    Writer_140E671F0* pWriter;              // 0x08
    Source_140E671F0* pSource;              // 0x10
    char unk18[0x1C - 0x18];
    uint32_t nSkip;                         // 0x1C
    char unk20[0x28 - 0x20];
    const Part_140E671F0* pParts;           // 0x28
    uint32_t nParts;                        // 0x30
};
struct Range_140E671F0
{
    const Task_140E671F0* pTask;            // 0x00
    uint32_t nFirstIn;                      // 0x08
    uint32_t nFirstOut;                     // 0x0C
    char unk10[0x14 - 0x10];
    uint32_t nMax;                          // 0x14
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

// Writes a range of elements out through the task's writer, with the types and the index map where the task has them.
// 0x0000000140E671F0
void sub_0000000140E671F0(const StridedView_140E671F0<char>* pOut, const Range_140E671F0* pRange)
{
    const Task_140E671F0* const pTask = pRange->pTask;
    if (!pTask || !pOut->pData || !pOut->nCount)
        return;
    const uint32_t nStart = pTask->nSkip + pRange->nFirstOut;
    if (nStart > pOut->nCount)
        return;
    const uint32_t nPacket = pTask->pWriter->nPacket;
    const uint32_t nFit = (pOut->nCount - pTask->nSkip - pRange->nFirstOut) / nPacket;
    const uint32_t nCount = nFit < pRange->nMax ? nFit : pRange->nMax;
    StridedView_140E671F0<char> tOut;
    tOut.nStride = pOut->nStride;
    tOut.pData = pOut->pData + nStart * pOut->nStride;
    tOut.nCount = nCount * nPacket;
    const bool bTyped = pTask->pInfo->nKind != g_0000000141C48F60;
    const StridedView_140E671F0<const char> tIn(pTask->pSource->pData + pTask->pSource->nStride * pRange->nFirstIn, nCount, pTask->pSource->nStride);
    const Remap_140E671F0* const pRemap = pTask->pInfo->pRemap;
    if (pRemap && pRemap->nCount)
    {
        View_140E671F0<const uint32_t> tMap;
        tMap = pRemap->View();
        const Writer_140E671F0::Table* const pTable = pTask->pWriter->pTable;
        if (bTyped)
            pTable->pfnWriteTypedMapped(pTask->pWriter, tOut, tIn, StridedView_140E671F0<const Bone_140E671F0>(&pTask->pParts->t50, pTask->nParts, sizeof(Part_140E671F0)), StridedView_140E671F0<const Bone_140E671F0>(&pTask->pParts->t60, pTask->nParts, sizeof(Part_140E671F0)), tMap);
        else
            pTable->pfnWriteMapped(pTask->pWriter, tOut, tIn, StridedView_140E671F0<const Bone_140E671F0>(&pTask->pParts->t60, pTask->nParts, sizeof(Part_140E671F0)), tMap);
    }
    else
    {
        const Writer_140E671F0::Table* const pTable = pTask->pWriter->pTable;
        if (bTyped)
        pTable->pfnWriteTyped(pTask->pWriter, tOut, tIn, StridedView_140E671F0<const Bone_140E671F0>(&pTask->pParts->t50, pTask->nParts, sizeof(Part_140E671F0)));
        else
        pTable->pfnWrite(pTask->pWriter, tOut, tIn);
    }
}
