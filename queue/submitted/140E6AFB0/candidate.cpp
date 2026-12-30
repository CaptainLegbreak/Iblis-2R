void sub_0000000140794EA0(void* pTo, const void* pValue, unsigned int nCount, unsigned int nSize);   // 0x0000000140794EA0

// A run of items at an even distance; at no distance it is one item for all.
template<class T> struct View_140E6AFB0
{
    char* pFirst;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T& operator[](unsigned int n) const { return *reinterpret_cast<T*>(pFirst + n * nStride); }
    unsigned int Size() const { return nStride ? nStride * nCount : sizeof(T); }
    T* Begin() const { return reinterpret_cast<T*>(pFirst); }
    T* End() const { return reinterpret_cast<T*>(pFirst + Size()); }
};
struct Index_140E6AFB0
{
    unsigned short nBuffer;                 // 0x00
    unsigned short nItem;                   // 0x02
};
struct Job_140E6AFB0
{
    View_140E6AFB0<float> tTo;       // 0x00
    View_140E6AFB0<const Index_140E6AFB0> tIndices;             // 0x10
    View_140E6AFB0<const View_140E6AFB0<const float>> tBuffers;                // 0x20
};
// non-original: an unread argument that the image still stores.
struct Unread_140E6AFB0 { unsigned long long n; };

// Copies the value that each index names, from the buffer that it names; the last one fills what is left.
// 0x0000000140E6AFB0
void sub_0000000140E6AFB0(Unread_140E6AFB0 tUnread, const Job_140E6AFB0& tJob)
{
    Unread_140E6AFB0 tCopy = tUnread;
    if (tJob.tBuffers.Begin()->nStride == 0 && tJob.tTo.nStride == 4)
    {
        const Index_140E6AFB0& t = *tJob.tIndices.Begin();
        const View_140E6AFB0<const float>& tBuffer = tJob.tBuffers[t.nBuffer];
        sub_0000000140794EA0(tJob.tTo.pFirst, &tBuffer[t.nItem], tJob.tTo.nCount, 4);
        return;
    }
    float* pTo = tJob.tTo.Begin();
    float* const pEnd = tJob.tTo.End();
    const Index_140E6AFB0* p = tJob.tIndices.Begin();
    const unsigned int nStep = tJob.tIndices.nStride;
    const Index_140E6AFB0* const pLast = tJob.tIndices.End(); 
    if (p >= pLast)
        return;
    const float* pValue;
    do
    {
        pValue = &tJob.tBuffers[p->nBuffer][p->nItem];
        *pTo++ = *pValue;
        p = reinterpret_cast<const Index_140E6AFB0*>(reinterpret_cast<const char*>(p) + nStep);
    } while (p < pLast);
    while (pTo < pEnd)
        *pTo++ = *pValue;
}
