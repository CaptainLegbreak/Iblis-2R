struct Index_140ED9AC0
{
    unsigned int nValue;
};
extern Index_140ED9AC0 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the same 4 bytes as the class that the slots hold: this is its invalid value
template <class T> struct Array_140ED9AC0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    unsigned int Count() const { return nCount; }

    T* begin() { return pData; }
    T* end() { return pData + nCount; }
};
struct Slot_140ED9AC0
{
    unsigned int n00;                       // 0x00
    unsigned int nSource;                   // 0x04
    Index_140ED9AC0 nTarget;                 // 0x08
    unsigned int n0C;                       // 0x0C
};
struct Layer_140ED9AC0
{
    char aUnknown00[0x20];
    Array_140ED9AC0<Slot_140ED9AC0> tSlots;   // 0x20
};
struct Context_140ED9AC0;
struct Object_140ED9AC0
{
    char aUnknown00[0x88];
    Array_140ED9AC0<Index_140ED9AC0> tMap;    // 0x88
    bool bDone;                             // 0x98
    Context_140ED9AC0* pContext;             // 0xA0
    char aUnknownA8[0xB8 - 0xA8];
    char aSettings[0x20];                   // 0xB8
    Array_140ED9AC0<Layer_140ED9AC0*> tLayers;   // 0xD8
};
void sub_0000000140ECCBC0(Array_140ED9AC0<Index_140ED9AC0>* pMap, void* pSource, Context_140ED9AC0* pContext);   // 0x0000000140ECCBC0
bool sub_0000000140EDBD90(Object_140ED9AC0* pObject, Context_140ED9AC0* pContext);   // 0x0000000140EDBD90
void sub_0000000140F51280(Layer_140ED9AC0* pLayer, void* pSettings, Context_140ED9AC0* pContext);   // 0x0000000140F51280

template <class T> inline const T& Min_140ED9AC0(const T& a, const T& b) { return a < b ? a : b; }

// Remaps every layer's slots to the current context and lets each layer rebuild itself.
// 0x0000000140ED9AC0
void sub_0000000140ED9AC0(Object_140ED9AC0* pObject, void* pSource)
{
    if (pObject->bDone)
        return;
    Context_140ED9AC0* pContext = pObject->pContext;
    sub_0000000140ECCBC0(&pObject->tMap, pSource, pContext);
    if (!sub_0000000140EDBD90(pObject, pContext))
        return;
    for (unsigned int i = 0; i < pObject->tLayers.nCount; ++i)
    {
        Layer_140ED9AC0* pLayer = pObject->tLayers.pData[i];
        for (Slot_140ED9AC0& tSlot : pLayer->tSlots)
            tSlot.nTarget.nValue = 0;
        const unsigned int nMap = pObject->tMap.nCount;
        const unsigned int nCount = nMap < pLayer->tSlots.Count() ? nMap : pLayer->tSlots.Count();
        for (unsigned int j = 0; j < nCount; ++j)
        {
            Slot_140ED9AC0& tSlot = pLayer->tSlots.pData[j];
            const Index_140ED9AC0 nTarget = pObject->tMap.pData[tSlot.nSource];
            if (nTarget.nValue != g_0000000141C48F60.nValue)
                tSlot.nTarget = nTarget;
        }
        sub_0000000140F51280(pObject->tLayers.pData[i], pObject->aSettings, pContext);
    }
}
