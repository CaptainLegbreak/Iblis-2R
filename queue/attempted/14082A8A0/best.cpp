struct Registry_140536880;

bool sub_0000000140704B80(Registry_140536880* pRegistry, unsigned int nHandle);   // 0x0000000140704B80
void sub_0000000140833DF0(Registry_140536880* pRegistry, unsigned int nEntity);   // 0x0000000140833DF0
// iblis: differs the verified unit names the registry type Registry_1408342B0

struct Model_14082A8A0
{
    char pad000[0xC8];
    unsigned char nKind;                    // 0xC8
};

void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0

// An owned model, released with 0x14090D6F0.
struct ModelRef_14082A8A0
{
    Model_14082A8A0* pModel;

    ModelRef_14082A8A0& operator=(ModelRef_14082A8A0&& tOther)
    {
        if (pModel)
            sub_000000014090D6F0(pModel);
        pModel = tOther.pModel;
        tOther.pModel = nullptr;
        return *this;
    }
    ~ModelRef_14082A8A0()
    {
        if (pModel)
            sub_000000014090D6F0(pModel);
    }
};

struct Look_14082A8A0
{
    int aValues[4];                         // 0x00
};

// The component the entity gets.
struct Component_14082A8A0
{
    Look_14082A8A0 tLook;                   // 0x00
    int nVariant;                           // 0x10
    char pad14;
    unsigned char nFlag;                    // 0x15
    ModelRef_14082A8A0 tModel;              // 0x18
};

Component_14082A8A0* sub_000000014082A9B0(Registry_140536880* pRegistry, unsigned int nEntity);   // 0x000000014082A9B0

struct Desc_14082A8A0;

struct Models_14082A8A0
{
    ModelRef_14082A8A0 sub_0000000140901A50(const Desc_14082A8A0* pDesc, int nCount, int nIndex);
};

struct D2GlobalStateStrc
{
    char pad00000[0x15FC8];
    Models_14082A8A0 tModels;               // 0x15FC8
};
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30

bool sub_0000000140828660(Registry_140536880* pRegistry, unsigned int nEntity, Component_14082A8A0* pComponent);   // 0x0000000140828660

extern int g_0000000141EFC158;   // 0x0000000141EFC158
extern int g_00000001419F8524;   // 0x00000001419F8524

struct Desc_14082A8A0
{
    char pad00[0x9C];
    Look_14082A8A0 tLook;                   // 0x9C
    int nVariant;                           // 0xAC
    unsigned char nFlag;                    // 0xB0

    void sub_000000014082A8A0(unsigned int nEntity, Registry_140536880* pRegistry);
};

// Gives the entity the component built from this description, loading its model when the entity is new, then
// runs the follow-up for the entity.
// 0x000000014082A8A0
void Desc_14082A8A0::sub_000000014082A8A0(unsigned int nEntity, Registry_140536880* pRegistry)
{
    Component_14082A8A0* pComponent = sub_000000014082A9B0(pRegistry, nEntity);
    pComponent->tLook = tLook;
    pComponent->nVariant = nVariant;
    pComponent->nFlag = nFlag;
    if (!sub_0000000140704B80(pRegistry, nEntity))
    {
        pComponent->tLook.aValues[0] = tLook.aValues[0] ? tLook.aValues[0] : 1;
        pComponent->tModel = sub_000000014085BA30()->tModels.sub_0000000140901A50(this, 1, -1);
        if (pComponent->tModel.pModel->nKind == 4 && (g_0000000141EFC158 || g_00000001419F8524 > 0))
        {
            if (sub_0000000140828660(pRegistry, nEntity, pComponent))
                --g_00000001419F8524;
        }
    }
    sub_0000000140833DF0(pRegistry, nEntity);
}
