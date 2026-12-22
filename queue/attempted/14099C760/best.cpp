#include <intrin.h>

extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90

// Whether a format belongs to the class marked by bit 5 of its row.
inline bool IsTypedFormat_14099C760(unsigned char nFormat)
{
    return (g_0000000141671F90[nFormat] >> 5) & 1;
}

struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// The shared control block as these renderers use it: destroy at vtable +0x10, delete-this at +0x18.
struct RefCount_14099C760
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct SharedPtr_14099C760
{
    void* pObject;                          // 0x00
    RefCount_14099C760* pRef;               // 0x08

    ~SharedPtr_14099C760()
    {
        RefCount_14099C760* p = pRef;
        if (p)
        {
            if (_InterlockedDecrement(&p->nUses) == 0)
            {
                p->Destroy();
                if (!_InterlockedDecrement(&p->nWeaks))
                    p->DeleteThis();
            }
        }
    }
};

// An owning handle released through 0x14098C480.
struct Handle_14099C760
{
    sub_000000014098C480Strc* p;            // 0x00

    ~Handle_14099C760()
    {
        if (p)
            sub_000000014098C480(p);
    }
    Handle_14099C760& operator=(Handle_14099C760&& tOther)
    {
        if (p)
            sub_000000014098C480(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct Desc_14099C760
{
    char pad00[0x70];
    int n70;                                // 0x70
    unsigned char nFormat74;                // 0x74
    char pad75[0x7C - 0x75];
    unsigned char nFormat7C;                // 0x7C
    char pad7D[0xB0 - 0x7D];
    int nB0;                                // 0xB0
    char padB4[0xB8 - 0xB4];
    void* pB8;                              // 0xB8
    unsigned char nC0;                      // 0xC0
};

struct Source_14099C760
{
    char pad00[0x6C];
    unsigned char nFormat;                  // 0x6C
};

Handle_14099C760* sub_000000014087AD90(Instance_1415BB0D0* pState, Handle_14099C760* pResult, Desc_14099C760* pDesc, void* pObject);   // 0x000000014087AD90
// iblis: differs a member returning its handle by value: the state, the hidden result, then the arguments

struct View_14099C760
{
    Source_14099C760* pSource;              // 0x00
    char pad08[0x18 - 0x8];
    Handle_14099C760 tHandle;               // 0x18

    View_14099C760* Create(Desc_14099C760* pDesc, SharedPtr_14099C760 tObject);
};

// Fills in the description (format by the source's format class) and makes the view's handle from the object.
// 0x000000014099C760
View_14099C760* View_14099C760::Create(Desc_14099C760* pDesc, SharedPtr_14099C760 tObject)
{
    pDesc->nB0 = 1;
    pDesc->pB8 = reinterpret_cast<char*>(sub_000000014085BA30()) + 0x1CDC8;
    pDesc->nC0 = 3;
    unsigned char nFormat = pSource->nFormat;
    if (IsTypedFormat_14099C760(nFormat))
    {
        pDesc->nFormat7C = nFormat;
    }
    else
    {
        pDesc->n70 = 1;
        pDesc->nFormat74 = pSource->nFormat;
    }
    Handle_14099C760 tCreated;
    tHandle = static_cast<Handle_14099C760&&>(*sub_000000014087AD90(sub_000000014085BA30(), &tCreated, pDesc, tObject.pObject));
    return this;
}
