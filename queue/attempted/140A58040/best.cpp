// 0x0000000140A58040  binds the dirty constant-buffer slots of one shader stage: each run of dirty slots is uploaded
// and set with one call, through the plain or the offset-taking (11.1) context

#include <intrin.h>
#pragma intrinsic(_BitScanForward64, _BitScanReverse64, _bittest64)

struct ID3D11Buffer;

struct ID3D11DeviceContext_140A58040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void VSSetConstantBuffers(unsigned int nStart, unsigned int nCount, ID3D11Buffer* const* ppBuffers);
};

struct ID3D11DeviceContext1_140A58040
{
    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003(); virtual void Slot004();
    virtual void Slot005(); virtual void Slot006(); virtual void Slot007(); virtual void Slot008(); virtual void Slot009();
    virtual void Slot010(); virtual void Slot011(); virtual void Slot012(); virtual void Slot013(); virtual void Slot014();
    virtual void Slot015(); virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023(); virtual void Slot024();
    virtual void Slot025(); virtual void Slot026(); virtual void Slot027(); virtual void Slot028(); virtual void Slot029();
    virtual void Slot030(); virtual void Slot031(); virtual void Slot032(); virtual void Slot033(); virtual void Slot034();
    virtual void Slot035(); virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043(); virtual void Slot044();
    virtual void Slot045(); virtual void Slot046(); virtual void Slot047(); virtual void Slot048(); virtual void Slot049();
    virtual void Slot050(); virtual void Slot051(); virtual void Slot052(); virtual void Slot053(); virtual void Slot054();
    virtual void Slot055(); virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063(); virtual void Slot064();
    virtual void Slot065(); virtual void Slot066(); virtual void Slot067(); virtual void Slot068(); virtual void Slot069();
    virtual void Slot070(); virtual void Slot071(); virtual void Slot072(); virtual void Slot073(); virtual void Slot074();
    virtual void Slot075(); virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083(); virtual void Slot084();
    virtual void Slot085(); virtual void Slot086(); virtual void Slot087(); virtual void Slot088(); virtual void Slot089();
    virtual void Slot090(); virtual void Slot091(); virtual void Slot092(); virtual void Slot093(); virtual void Slot094();
    virtual void Slot095(); virtual void Slot096(); virtual void Slot097(); virtual void Slot098(); virtual void Slot099();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103(); virtual void Slot104();
    virtual void Slot105(); virtual void Slot106(); virtual void Slot107(); virtual void Slot108(); virtual void Slot109();
    virtual void Slot110(); virtual void Slot111(); virtual void Slot112(); virtual void Slot113(); virtual void Slot114();
    virtual void Slot115(); virtual void Slot116(); virtual void Slot117(); virtual void Slot118();
    virtual void VSSetConstantBuffers1(unsigned int nStart, unsigned int nCount, ID3D11Buffer* const* ppBuffers,
                                       const unsigned int* pFirstConstant, const unsigned int* pNumConstants);
};

struct ID3D11Buffer_140A57060;
struct UploadBuffer_140A57060
{
    char unk0x00[0x08];
    ID3D11Buffer_140A57060* pStatic;            // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned int nSize;                         // 0x14
    char* pData;                                // 0x18
    ID3D11Buffer_140A57060* aBuffers[5];        // 0x20
};
struct CmdQueue_140A57060
{
    ID3D11Buffer_140A57060* UploadConstants(UploadBuffer_140A57060* pBuffer, unsigned int nKey, unsigned int nOffset, unsigned int nSize);   // 0x0000000140A57060
};

struct ID3D11Buffer_140A56E30;
struct UploadBuffer_140A56E30;
struct CmdQueue_140A56E30
{
    ID3D11Buffer_140A56E30* Upload(UploadBuffer_140A56E30* pBuffer, unsigned int nSlot, unsigned int nOffset, unsigned int nSize);   // 0x0000000140A56E30
};

// The command queue as this function sees it: the immediate context and its 11.1 interface.
struct Queue_140A58040
{
    char unk0x00[0x20];
    ID3D11DeviceContext_140A58040* pContext;    // 0x20
    ID3D11DeviceContext1_140A58040* pContext1;  // 0x28
};

// One constant-buffer slot: the upload buffer and the range in 16-byte constants.
struct Binding_140A58040
{
    UploadBuffer_140A57060* pBuffer;            // 0x00
    unsigned int nFirst;                        // 0x08
    unsigned int nCount;                        // 0x0C
};

struct StageState_140A58040
{
    bool bUseOffsets;                           // 0x000
    char unk0x001[0x15F];
    Binding_140A58040 aBindings[14];            // 0x160
    unsigned long long nDirty;                  // 0x240

    void Flush(Queue_140A58040* pQueue);
};

// 0x0000000140A58040
void StageState_140A58040::Flush(Queue_140A58040* pQueue)
{
    if (nDirty)
    {
        unsigned long nLast;
        _BitScanReverse64(&nLast, nDirty);
        unsigned long nSlot;
        _BitScanForward64(&nSlot, nDirty);
        while (nSlot <= nLast)
        {
            unsigned long nRun;
            if (_bittest64((const long long*)&nDirty, nSlot))
            {
                _BitScanForward64(&nRun, ~nDirty >> nSlot);
                for (unsigned int i = nSlot; i < nSlot + nRun; ++i)
                    aBindings[i] = Binding_140A58040();

                if (!bUseOffsets)
                {
                    ID3D11Buffer* aBuffers[14];
                    Binding_140A58040* pBinding = &aBindings[nSlot];
                    unsigned int nKey = nSlot << 16;
                    ID3D11Buffer** ppOut = aBuffers;
                    for (unsigned long long i = nRun; i; --i, ++pBinding, nKey += 0x10000, ++ppOut)
                    {
                        Binding_140A58040& tBinding = *pBinding;
                        ID3D11Buffer_140A57060* pBuffer = nullptr;
                        if (tBinding.pBuffer)
                        {
                            pBuffer = tBinding.pBuffer->pStatic;
                            if (tBinding.pBuffer->pData)
                            {
                                unsigned int nSize = tBinding.nCount << 4;
                                pBuffer = ((CmdQueue_140A57060*)pQueue)->UploadConstants(tBinding.pBuffer, (nSize >> 4) | nKey, tBinding.nFirst << 4, nSize);
                            }
                        }
                        *ppOut = (ID3D11Buffer*)pBuffer;
                    }
                    static void (ID3D11DeviceContext_140A58040::*const s_pfnSet)(unsigned int, unsigned int, ID3D11Buffer* const*) = &ID3D11DeviceContext_140A58040::VSSetConstantBuffers;
                    (pQueue->pContext->*s_pfnSet)(nSlot, nRun, aBuffers);
                }
                else
                {
                    ID3D11Buffer* aBuffers[14];
                    unsigned int aFirst[14];
                    unsigned int aCount[14];
                    Binding_140A58040* pBinding = &aBindings[nSlot];
                    for (unsigned long long i = 0; i < nRun; ++i, ++pBinding)
                    {
                        Binding_140A58040& tBinding = *pBinding;
                        aBuffers[i] = (ID3D11Buffer*)((CmdQueue_140A56E30*)pQueue)->Upload((UploadBuffer_140A56E30*)tBinding.pBuffer, 4, tBinding.nFirst << 4, tBinding.nCount << 4);
                        aFirst[i] = tBinding.nFirst;
                        aCount[i] = tBinding.nCount;
                    }
                    static void (ID3D11DeviceContext1_140A58040::*const s_pfnSet1)(unsigned int, unsigned int, ID3D11Buffer* const*, const unsigned int*, const unsigned int*) = &ID3D11DeviceContext1_140A58040::VSSetConstantBuffers1;
                    (pQueue->pContext1->*s_pfnSet1)(nSlot, nRun, aBuffers, aFirst, aCount);
                }
            }
            else
            {
                _BitScanForward64(&nRun, nDirty >> nSlot);
            }
            nSlot += nRun;
        }
    }
    nDirty = 0;
}
