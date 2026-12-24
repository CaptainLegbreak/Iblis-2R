// iblis: std:c++17
#include <cstdlib>
#include <atomic>

extern const unsigned int g_0000000141590210[];   // 0x0000000141590210

// Whether a format belongs to the class marked by bit 5 of its row.
inline bool IsTypedFormat_140929B20(unsigned char nFormat)
{
    return (g_0000000141590210[nFormat] >> 5) & 1;
}

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

// The shared control block as these renderers use it: destroy at vtable +0x10, delete-this at +0x18.
struct RefCount_140929B20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                    // 0x08
    std::atomic<int> nWeaks;                   // 0x0C
};

struct SharedPtr_140929B20
{
    void* pObject;                          // 0x00
    RefCount_140929B20* pRef;               // 0x08

    ~SharedPtr_140929B20()
    {
        RefCount_140929B20* p = pRef;
        if (p)
        {
            if (p->nUses.fetch_sub(1) == 1)
            {
                p->Destroy();
                if (p->nWeaks.fetch_sub(1) - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

// An owning handle released through 0x1409198E0.
struct Handle_140929B20
{
    sub_00000001409198E0Strc* p;            // 0x00

    ~Handle_140929B20()
    {
        if (p)
            sub_00000001409198E0(p);
    }
    Handle_140929B20& operator=(Handle_140929B20&& tOther)
    {
        if (p)
            sub_00000001409198E0(p);
        p = tOther.p;
        tOther.p = nullptr;
        return *this;
    }
};

struct Desc_140929B20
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

struct Source_140929B20
{
    char pad00[0x6C];
    unsigned char nFormat;                  // 0x6C
};

struct Instance_14152C930
{
    // The state makes a handle from a description and an object.
    Handle_140929B20 sub_0000000140809BB0(Desc_140929B20* pDesc, void* pObject);   // 0x0000000140809BB0
};

struct View_140929B20
{
    Source_140929B20* pSource;              // 0x00
    char pad08[0x18 - 0x8];
    Handle_140929B20 tHandle;               // 0x18

    View_140929B20* Create(Desc_140929B20* pDesc, SharedPtr_140929B20 tObject);
};

// Fills in the description (format by the source's format class) and makes the view's handle from the object.
// 0x0000000140929B20
View_140929B20* View_140929B20::Create(Desc_140929B20* pDesc, SharedPtr_140929B20 tObject)
{
    pDesc->nB0 = 1;
    pDesc->pB8 = reinterpret_cast<char*>(sub_00000001407EA880()) + 0x1CDB8;
    pDesc->nC0 = 3;
    unsigned char nFormat = pSource->nFormat;
    if (IsTypedFormat_140929B20(nFormat))
    {
        pDesc->nFormat7C = (pSource->nFormat);
    }
    else
    {
        pDesc->n70 = 1;
        pDesc->nFormat74 = pSource->nFormat;
    }
    tHandle = sub_00000001407EA880()->sub_0000000140809BB0(pDesc, tObject.pObject);
    return this;
}
