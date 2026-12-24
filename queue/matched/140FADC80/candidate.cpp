// iblis: std:c++17
// An index into an array; the shared invalid one means "none".
struct Index_140FADA00
{
    int nValue;
};
extern Index_140FADA00 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int

struct V3
{
    float x, y, z;
};
extern float g_0000000141F78F58;   // 0x0000000141F78F58
// 0x0000000140F9E3B0
static __declspec(noinline) V3* sub_0000000140F9E3B0(V3* p)
{
    float v = g_0000000141F78F58;
    p->x = v;
    p->y = v;
    p->z = v;
    return p;
}

// Where an element lives: which storage, and its place there.
struct Place_140FADA00
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_140FADA00
{
    unsigned int n00;                       // 0x00
    Place_140FADA00 tPlace;                 // 0x04
};

struct Handles_140FADA00
{
    char aPad00[0x28];
    Slot_140FADA00** ppPages;               // 0x28: 128 slots each

    inline const Place_140FADA00& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_140FADA00
{
    const char* pData;
    unsigned int nStride;

    inline View_140FADA00() : pData(nullptr), nStride(0) {}
    inline View_140FADA00(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

struct Stream_140FADA00
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_140FADA00<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_140FADA00<T>(pData, nCount, nStride);
        return View_140FADA00<T>();
    }
};

struct Storage_140FADA00
{
    char aPad00[0x28];
    Stream_140FADA00* pStreams;             // 0x28

    const Stream_140FADA00& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_140FADA00
{
    char aPad00[0x38];
    Storage_140FADA00** ppStorages;         // 0x38

    template<class T>
    inline View_140FADA00<T> GetStream(unsigned int nStorage, Index_140FADA00 tStream) const
    {
        if (tStream.nValue != g_0000000141C48F60.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_140FADA00<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_140FADA00& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; the default without an element.
// 0x0000000140FADC80
void sub_0000000140FADC80(Index_140FADA00 tStream, const Handles_140FADA00* pHandles, Index_140FADA00 tHandle, const Storages_140FADA00* pStorages, V3* pOut)
{
    if (tHandle.nValue != g_0000000141C48F60.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *pOut = pStorages->GetStream<V3>(nStorage, tStream)[nElement];
        return;
    }
    V3 tDefault;
    *pOut = *sub_0000000140F9E3B0(&tDefault);
}
