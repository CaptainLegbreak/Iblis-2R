// Finds the positions of the colour, depth and id outputs in a list of pairs and keeps them, then goes on to 0x140EF0A90.
struct Pair_EF0A90
{
    int first;                              // 0x00
    int second;                             // 0x04
};
struct Source_EF0A90
{
    char prefix[0x10];
    Pair_EF0A90* pairs;                     // 0x10
    unsigned size;                          // 0x18
    unsigned capacity;                      // 0x1C
};
struct Owner_140EF1AD0
{
    char unk0x00[0x28];
    Source_EF0A90* pSource;                 // 0x28
};
struct Target_140EF1AD0
{
    int n00;                                // 0x00
    int nFormat;                            // 0x04
    int n08;                                // 0x08
};
struct Targets_140EF1AD0
{
    Target_140EF1AD0* pData;                // 0x00
    unsigned int nCount;                    // 0x08
};
struct Index_141031CD0
{
    int nValue;
};
struct Self_EF0A90
{
    Index_141031CD0 generation;                  // 0x00
    Index_141031CD0 n04;                              // 0x04
    char unk0x08[0x28];
    unsigned long long handle;              // 0x30
    Owner_140EF1AD0* value;                 // 0x38
    Index_141031CD0 n40;                              // 0x40
    Index_141031CD0 n44;                              // 0x44
    unsigned char bSpecial : 1;             // 0x48
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int
bool sub_0000000140EF0A90(Self_EF0A90* self, const unsigned long long* value, unsigned long long handle, Source_EF0A90* source);   // 0x0000000140EF0A90

// The value kept under a key, or the shared "none".
inline Index_141031CD0 Find_140EF1AD0(const Source_EF0A90* pSource, int nKey)
{
    for (const Pair_EF0A90* p = pSource->pairs, * pEnd = pSource->pairs + pSource->size; p != pEnd; ++p)
    {
        if (p->first == nKey)
            return Index_141031CD0{ p->second };
    }
    return (*(Index_141031CD0*)&g_0000000141D38140);
}

// 0x0000000140EF1AD0
bool sub_0000000140EF1AD0(Self_EF0A90* self, Owner_140EF1AD0* const* value, unsigned long long handle, const Targets_140EF1AD0* pTargets)
{
    Source_EF0A90* pSource = (*value)->pSource;
    self->handle = handle;
    self->value = *value;
    self->generation = Find_140EF1AD0(pSource, 0);
    self->n04 = Find_140EF1AD0(pSource, 2);
    self->n40 = Find_140EF1AD0(pSource, 1);
    self->n44 = Find_140EF1AD0(pSource, 14);
    self->bSpecial = self->n40.nValue != (*(Index_141031CD0*)&g_0000000141D38140).nValue && (unsigned int)self->n40.nValue < pTargets->nCount && pTargets->pData[(unsigned int)self->n40.nValue].nFormat == 0x21;
    return sub_0000000140EF0A90(self, reinterpret_cast<const unsigned long long*>(value), handle, pSource);
}
