#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
extern const char g_0000000141792910[];   // 0x0000000141792910
struct __declspec(novtable) StringStream : OutStream   // vtable 0x0000000141792910
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_0000000141792910;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};

struct Array_1410F41A0;
struct Array_1410F4430;
struct Array_14005CC30;
struct Map_140095510;
struct D2Object141101C00Strc;
struct Owner;
struct Session_141101A60;
struct Object_141101950;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
void sub_0000000141101790(Owner* pOwner);   // 0x0000000141101790
void sub_0000000141101C00(D2Object141101C00Strc* pObject);   // 0x0000000141101C00
void sub_0000000141101950(void* pUnused, Object_141101950* pObject);   // 0x0000000141101950
struct Deleter_141101A60
{
    void operator()(Session_141101A60* pSession) const;   // 0x0000000141101A60
};

struct Handlers_1410FDC20
{
    char aData[0x18];

    ~Handlers_1410FDC20()
    {
        sub_00000001410F41A0((Array_1410F41A0*)this);
        sub_00000001410F4430((Array_1410F4430*)this);
    }
};
struct Base_1410FDC20
{
    virtual ~Base_1410FDC20() {}

    void* p08;                              // 0x08
    Handlers_1410FDC20 tHandlers;           // 0x10
};
struct SessionPointer
{
    SessionPointer();
    Session_141101A60* p;                   // 0x00
    ~SessionPointer()
    {
        if (p)
            Deleter_141101A60()(p);
    }
};
struct ObjectPointer
{
    Object_141101950* p;                    // 0x00
    ~ObjectPointer()
    {
        if (p)
            sub_0000000141101950(nullptr, p);
    }
};
struct Interface_1410FDC20
{
    virtual void Destroy(int nFlags);
};
struct InterfacePointer
{
    Interface_1410FDC20* p;                 // 0x00
    ~InterfacePointer()
    {
        if (p)
            p->Destroy(1);
    }
};
struct RecordPointer
{
    RecordPointer();
    D2Object141101C00Strc* p;               // 0x00
    ~RecordPointer()
    {
        if (D2Object141101C00Strc* const pRecord = p)
        {
            sub_0000000141101C00(pRecord);
            GetAllocator()->Free(pRecord);
        }
    }
};
struct Strings { char aData[0x18]; ~Strings() { sub_000000014005CC30((Array_14005CC30*)this); } };
struct Nodes { char aData[0x20]; ~Nodes() { sub_0000000141101790((Owner*)this); } };
struct Names { char aData[0x20]; ~Names() { sub_0000000140095510((Map_140095510*)this); } };

struct Client_1410FDC20 : Base_1410FDC20
{
    Client_1410FDC20();
    ~Client_1410FDC20() override {}

    SessionPointer tSession;                // 0x028
    ObjectPointer tObject;                  // 0x030
    char pad038[0x10];
    InterfacePointer tInterface;            // 0x048
    char pad050[0x08];
    String tName;                           // 0x058
    RecordPointer tRecord;                  // 0x080
    char pad088[0x08];
    StringStream tStream;                   // 0x090
    Strings tStrings;                       // 0x118
    Nodes tNodes;                           // 0x130
    Names tNames;                           // 0x150
    String tAddress;                        // 0x170
    String tToken;                          // 0x198

};
static_assert(sizeof(Client_1410FDC20) == 0x1C0, "offsets");

// The constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared).
Client_1410FDC20::Client_1410FDC20() {}

// The client's deleting destructor: tears every member down in reverse order and frees the object when bit 0 is set.
// 0x00000001410FDC20 thunk vdtor:Client_1410FDC20
