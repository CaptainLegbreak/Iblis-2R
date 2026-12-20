// Move constructor: takes over the shared pointer, copies the plain members, and moves the type-erased callable
// held in a local buffer (moved into ours through its virtual Move, then destroyed in the source).
#include <chrono>

struct Callable_140597870
{
    virtual ~Callable_140597870() = 0;
    virtual void CopyTo(void* pStorage) const = 0;
    virtual void MoveTo(void* pStorage) = 0;
};

struct Storage_140597870
{
    void* aWords[8];                        // 0x00
    bool bHasValue;                         // 0x40
};

struct Function_140597870
{
    Storage_140597870 tData;                // 0x00

    Callable_140597870* Get()
    {
        return reinterpret_cast<Callable_140597870*>(&tData);
    }

    void Reset()
    {
        if (tData.bHasValue)
        {
            Get()->~Callable_140597870();
        }
        tData.bHasValue = false;
    }

    Function_140597870(Function_140597870&& tOther)
        : tData()
    {
        tData.bHasValue = false;
        if (tOther.tData.bHasValue)
        {
            tOther.Get()->MoveTo(&tData);
            tOther.Reset();
            tData.bHasValue = true;
        }
    }
};

struct SharedPtr_140597870
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    SharedPtr_140597870(SharedPtr_140597870&& tOther)
        : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        tOther.pObject = 0;
        tOther.pControl = 0;
    }
};

struct Vector4_140597870
{
    float a[4];
};

struct Block_140597870
{
    void* a[12];
};

struct Object_140597870
{
    SharedPtr_140597870 tShared;            // 0x00
    void* p10;                              // 0x10
    std::chrono::duration<double> f18;      // 0x18
    int n20;                                // 0x20
    Vector4_140597870 v24;                  // 0x24
    Block_140597870 tBlock38;               // 0x38
    void* p98;                              // 0x98
    Function_140597870 tCallback;           // 0xA0

    Object_140597870(Object_140597870&& tOther);
};

// 0x0000000140597870
Object_140597870::Object_140597870(Object_140597870&& tOther) = default;
