// Adapted from D2MOO's STATLIST_SetExpireFrame (MIT) for the x64 stat-list layout.
struct D2StatListStrc
{
    char pad0[0x1c];
    unsigned int dwFlags;
    int nState;
    float fExpireFrame;
};

constexpr unsigned int STATLIST_NEWLENGTH = 2;

// 0x00000001402F7AB0
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (pStatList)
    {
        if (nExpireFrame > 0)
            pStatList->dwFlags |= STATLIST_NEWLENGTH;
        pStatList->fExpireFrame = static_cast<float>(nExpireFrame);
    }
}

