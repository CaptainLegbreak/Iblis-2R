// Finds the positions of the colour, depth and id outputs in a list of pairs and keeps them, then goes on to 0x140E6C760.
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
struct Owner_140E6D7A0
{
    char unk0x00[0x28];
    Source_EF0A90* pSource;                 // 0x28
};
struct Target_140E6D7A0
{
    int n00;                                // 0x00
    int nFormat;                            // 0x04
    int n08;                                // 0x08
};
struct Targets_140E6D7A0
{
    Target_140E6D7A0* pData;                // 0x00
    unsigned int nCount;                    // 0x08
};
struct Index_140FADA00
{
    int nValue;
};
struct Self_EF0A90
{
    Index_140FADA00 generation;                  // 0x00
    Index_140FADA00 n04;                              // 0x04
    char unk0x08[0x28];
    unsigned long long handle;              // 0x30
    Owner_140E6D7A0* value;                 // 0x38
    Index_140FADA00 n40;                              // 0x40
    Index_140FADA00 n44;                              // 0x44
    unsigned char bSpecial : 1;             // 0x48
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
bool sub_0000000140E6C760(Self_EF0A90* self, const unsigned long long* value, unsigned long long handle, Source_EF0A90* source);   // 0x0000000140E6C760

// The value kept under a key, or the shared "none".
inline Index_140FADA00 Find_140E6D7A0(const Source_EF0A90* pSource, int nKey)
{
    for (const Pair_EF0A90* p = pSource->pairs, * pEnd = pSource->pairs + pSource->size; p != pEnd; ++p)
    {
        if (p->first == nKey)
            return Index_140FADA00{ p->second };
    }
    return (*(Index_140FADA00*)&g_0000000141C48F60);
}

// 0x0000000140E6D7A0
bool sub_0000000140E6D7A0(Self_EF0A90* self, Owner_140E6D7A0* const* value, unsigned long long handle, const Targets_140E6D7A0* pTargets)
{
    Source_EF0A90* pSource = (*value)->pSource;
    self->handle = handle;
    self->value = *value;
    self->generation = Find_140E6D7A0(pSource, 0);
    self->n04 = Find_140E6D7A0(pSource, 2);
    self->n40 = Find_140E6D7A0(pSource, 1);
    self->n44 = Find_140E6D7A0(pSource, 14);
    self->bSpecial = self->n40.nValue != (*(Index_140FADA00*)&g_0000000141C48F60).nValue && (unsigned int)self->n40.nValue < pTargets->nCount && pTargets->pData[(unsigned int)self->n40.nValue].nFormat == 0x21;
    return sub_0000000140E6C760(self, reinterpret_cast<const unsigned long long*>(value), handle, pSource);
}
