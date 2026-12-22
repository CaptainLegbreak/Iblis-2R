// iblis: std:c++17
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    int nValue;
};
extern Index_141031CD0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct V3
{
    float x, y, z;
};
extern float g_0000000142068548;   // 0x0000000142068548
// 0x0000000141022680
static __declspec(noinline) V3* sub_0000000141022680(V3* p)
{
    float v = g_0000000142068548;
    p->x = v;
    p->y = v;
    p->z = v;
    return p;
}

// Where an element lives: which storage, and its place there.
struct Place_141031CD0
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_141031CD0
{
    unsigned int n00;                       // 0x00
    Place_141031CD0 tPlace;                 // 0x04
};

struct Handles_141031CD0
{
    char aPad00[0x28];
    Slot_141031CD0** ppPages;               // 0x28: 128 slots each

    inline const Place_141031CD0& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_141031CD0
{
    const char* pData;
    unsigned int nStride;

    inline View_141031CD0() : pData(nullptr), nStride(0) {}
    inline View_141031CD0(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

struct Stream_141031CD0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_141031CD0<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_141031CD0<T>(pData, nCount, nStride);
        return View_141031CD0<T>();
    }
};

struct Storage_141031CD0
{
    char aPad00[0x28];
    Stream_141031CD0* pStreams;             // 0x28

    const Stream_141031CD0& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_141031CD0
{
    char aPad00[0x38];
    Storage_141031CD0** ppStorages;         // 0x38

    template<class T>
    inline View_141031CD0<T> GetStream(unsigned int nStorage, Index_141031CD0 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_141031CD0<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_141031CD0& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; the default without an element.
// 0x0000000141031F50
void sub_0000000141031F50(Index_141031CD0 tStream, const Handles_141031CD0* pHandles, Index_141031CD0 tHandle, const Storages_141031CD0* pStorages, V3* pOut)
{
    if (tHandle.nValue != g_0000000141D38140.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *pOut = pStorages->GetStream<V3>(nStorage, tStream)[nElement];
        return;
    }
    V3 tDefault;
    *pOut = *sub_0000000141022680(&tDefault);
}
