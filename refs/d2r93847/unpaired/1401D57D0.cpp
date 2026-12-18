// DebugPanel.cpp: std::vector<Entry>::clear() for the panel's 0x68-byte entries at +0x38 (MSVC STL: destroy the
// range with the entry's destructor 0x1401D5360, then last = first).

struct sub_00000001401D57D0_Entry
{
    char _unk0x00[0x68];

    ~sub_00000001401D57D0_Entry();   // 0x00000001401D5360
};

struct sub_00000001401D57D0_Panel
{
    char _unk0x00[0x38];
    sub_00000001401D57D0_Entry* pFirst;                // +0x38
    sub_00000001401D57D0_Entry* pLast;                 // +0x40
    sub_00000001401D57D0_Entry* pEnd;                  // +0x48
};

inline void sub_00000001401D57D0_DestroyRange(sub_00000001401D57D0_Entry* pFirst, sub_00000001401D57D0_Entry* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~sub_00000001401D57D0_Entry();
    }
}

// 0x00000001401D57D0
void sub_00000001401D57D0(sub_00000001401D57D0_Panel* pPanel)
{
    sub_00000001401D57D0_Entry*& pFirst = pPanel->pFirst;
    sub_00000001401D57D0_Entry*& pLast = pPanel->pLast;
    sub_00000001401D57D0_DestroyRange(pFirst, pLast);
    pLast = pFirst;
}
