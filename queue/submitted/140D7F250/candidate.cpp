struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link
{
    Link* pNext;                            // 0x00
    Link* pPrevious;                        // 0x08
};
struct SystemList
{
    void* p00;                              // 0x00
    Link tHead;                             // 0x08
};
struct Vector
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
inline bool operator!=(const Vector& a, const Vector& b) { return a.x != b.x || a.y != b.y || a.z != b.z; }
struct Listener
{
    Vector tPosition;                       // 0x00
    Vector tLastPosition;                   // 0x0C
    Vector tVelocity;                       // 0x18
    Vector tLastVelocity;                   // 0x24
    Vector tUp;                             // 0x30
    Vector tLastUp;                         // 0x3C
    Vector tFront;                          // 0x48
    Vector tLastFront;                      // 0x54
    Vector tRight;                          // 0x60
    bool bMoved;                            // 0x6C
    bool bRotated;                          // 0x6D
};
struct System
{
    char unk0x0000[8];
    Link tLink;                             // 0x0008
    char unk0x0018[0x18];
    unsigned int nFlags;                    // 0x0030  2: a right-handed world
    char unk0x0034[0x914C];
    Listener tListener;                     // 0x9180
};

// Checks that a system is one of those that exist.
inline int Validate(System* pSystem, System** ppSystem)
{
    if (!pSystem)
        return 0x24;
    SystemList* const pList = static_cast<SystemList*>(g_0000000141998658->pFirst);
    Link* pLink = pList->tHead.pNext;
    do
    {
        if (pLink == &pSystem->tLink)
        {
            *ppSystem = pSystem;
            return 0;
        }
        pLink = pLink->pNext;
    } while (pLink != &pList->tHead);
    return 0x24;
}

inline int SetListener(System* pSystem, const Vector* pPosition, const Vector* pVelocity, const Vector* pForward, const Vector* pUp)
{
    Listener* const pListener = &pSystem->tListener;
    if (pForward)
    {
        if (pListener->tLastFront != *pForward)
            pListener->bRotated = true;
        pListener->tLastFront = pListener->tFront;
        pListener->tFront = *pForward;
    }
    if (pUp)
    {
        if (pListener->tLastUp != *pUp)
            pListener->bRotated = true;
        pListener->tLastUp = pListener->tUp;
        pListener->tUp = *pUp;
    }
    if (pPosition)
    {
        if (pListener->tLastPosition != *pPosition)
            pListener->bMoved = true;
        pListener->tPosition = *pPosition;
        pListener->tLastPosition = pListener->tPosition;
    }
    if (pVelocity)
    {
        if (pListener->tLastVelocity != *pVelocity)
            pListener->bMoved = true;
        pListener->tLastVelocity = pListener->tVelocity;
        pListener->tVelocity = *pVelocity;
    }
    Vector tUp = pListener->tUp;
    Vector tFront = pListener->tFront;
    if (pSystem->nFlags & 2)
    {
        tUp.z = -tUp.z;
        tFront.z = -tFront.z;
    }
    pListener->tRight.x = tUp.y * tFront.z - tUp.z * tFront.y;
    pListener->tRight.y = tUp.z * tFront.x - tUp.x * tFront.z;
    pListener->tRight.z = tUp.x * tFront.y - tUp.y * tFront.x;
    return 0;
}

// FMOD::System::set3DListenerAttributes; there is one listener, so its number is never read.
// 0x0000000140D7F250
int sub_0000000140D7F250(System* pThis, int nListener, const Vector* pPosition, const Vector* pVelocity, const Vector* pForward, const Vector* pUp)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return SetListener(pSystem, pPosition, pVelocity, pForward, pUp);
}
