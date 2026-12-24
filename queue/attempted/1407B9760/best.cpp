struct Registry_1404C7FE0;

bool sub_0000000140694F30(Registry_1404C7FE0* pRegistry, unsigned int nHandle);   // 0x0000000140694F30
void sub_00000001407C2CB0(Registry_1404C7FE0* pRegistry, unsigned int nEntity);   // 0x00000001407C2CB0
// iblis: differs the verified unit names the registry type Registry_1407C3170

struct Model_1407B9760
{
    char pad000[0xC8];
    unsigned char nKind;                    // 0xC8
};

void sub_000000014089C0D0(void* pItem);   // 0x000000014089C0D0

// An owned model, released with 0x14089C0D0.
struct ModelRef_1407B9760
{
    Model_1407B9760* pModel;

    ModelRef_1407B9760& operator=(ModelRef_1407B9760&& tOther)
    {
        if (pModel)
            sub_000000014089C0D0(pModel);
        pModel = tOther.pModel;
        tOther.pModel = nullptr;
        return *this;
    }
    ~ModelRef_1407B9760()
    {
        if (pModel)
            sub_000000014089C0D0(pModel);
    }
};

struct Look_1407B9760
{
    int aValues[4];                         // 0x00
};

// The component the entity gets.
struct Component_1407B9760
{
    Look_1407B9760 tLook;                   // 0x00
    int nVariant;                           // 0x10
    char pad14;
    unsigned char nFlag;                    // 0x15
    ModelRef_1407B9760 tModel;              // 0x18
};

Component_1407B9760* sub_00000001407B9870(Registry_1404C7FE0* pRegistry, unsigned int nEntity);   // 0x00000001407B9870

struct Desc_1407B9760;

struct Models_1407B9760
{
    ModelRef_1407B9760 sub_00000001408904B0(const Desc_1407B9760* pDesc, int nCount, int nIndex);
};

struct D2GlobalStateStrc
{
    char pad00000[0x15FC8];
    Models_1407B9760 tModels;               // 0x15FC8
};
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880

bool sub_00000001407B7560(Registry_1404C7FE0* pRegistry, unsigned int nEntity, Component_1407B9760* pComponent);   // 0x00000001407B7560

extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
extern int g_0000000141C1C368;   // 0x0000000141C1C368

struct Desc_1407B9760
{
    char pad00[0x9C];
    Look_1407B9760 tLook;                   // 0x9C
    int nVariant;                           // 0xAC
    unsigned char nFlag;                    // 0xB0

    void sub_00000001407B9760(unsigned int nEntity, Registry_1404C7FE0* pRegistry);
};

// Gives the entity the component built from this description, loading its model when the entity is new, then
// runs the follow-up for the entity.
// 0x00000001407B9760
void Desc_1407B9760::sub_00000001407B9760(unsigned int nEntity, Registry_1404C7FE0* pRegistry)
{
    Component_1407B9760* pComponent = sub_00000001407B9870(pRegistry, nEntity);
    pComponent->tLook = tLook;
    pComponent->nVariant = nVariant;
    pComponent->nFlag = nFlag;
    if (!sub_0000000140694F30(pRegistry, nEntity))
    {
        pComponent->tLook.aValues[0] = tLook.aValues[0] ? tLook.aValues[0] : 1;
        pComponent->tModel = sub_00000001407EA880()->tModels.sub_00000001408904B0(this, 1, -1);
        if (pComponent->tModel.pModel->nKind == 4 && (g_0000000141E0CEE8 || g_0000000141C1C368 > 0))
        {
            if (sub_00000001407B7560(pRegistry, nEntity, pComponent))
                --g_0000000141C1C368;
        }
    }
    sub_00000001407C2CB0(pRegistry, nEntity);
}
