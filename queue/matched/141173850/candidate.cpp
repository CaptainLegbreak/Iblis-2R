// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_141173850
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
extern void* g_0000000141F66290;   // 0x0000000141F66290
extern void* g_0000000141E0F848;   // 0x0000000141E0F848
extern void* g_0000000141F66348;   // 0x0000000141F66348
extern void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
extern void* g_0000000141F66488;   // 0x0000000141F66488
extern void* g_0000000141E0F918;   // 0x0000000141E0F918
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F663B8;   // 0x0000000141F663B8
extern void* g_0000000141E0F938;   // 0x0000000141E0F938
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F663E8;   // 0x0000000141F663E8
extern void* g_0000000141E0F8D0;   // 0x0000000141E0F8D0
extern void* g_0000000141F662F0;   // 0x0000000141F662F0
extern void* g_0000000141E0F8E8;   // 0x0000000141E0F8E8
extern void* g_0000000141F66270;   // 0x0000000141F66270
extern void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
extern void* g_0000000141F662A8;   // 0x0000000141F662A8
extern void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
extern void* g_0000000141F66478;   // 0x0000000141F66478
extern void* g_0000000141E0F868;   // 0x0000000141E0F868
extern void* g_0000000141F66458;   // 0x0000000141F66458
extern void* g_0000000141E0F850;   // 0x0000000141E0F850
extern void* g_0000000141F66408;   // 0x0000000141F66408
extern void* g_0000000141E0F928;   // 0x0000000141E0F928
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66390;   // 0x0000000141F66390
extern void* g_0000000141E0F898;   // 0x0000000141E0F898
extern void* g_0000000141F66278;   // 0x0000000141F66278
extern void* g_0000000141E0F908;   // 0x0000000141E0F908
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F663F0;   // 0x0000000141F663F0
extern void* g_0000000141E0F828;   // 0x0000000141E0F828
extern void* g_0000000141F66380;   // 0x0000000141F66380
extern void* g_0000000141E0F8A8;   // 0x0000000141E0F8A8
extern void* g_0000000141F66268;   // 0x0000000141F66268
extern void* g_0000000141E0F890;   // 0x0000000141E0F890
extern void* g_0000000141F664B8;   // 0x0000000141F664B8
extern void* g_0000000141E0F910;   // 0x0000000141E0F910
extern void* g_0000000141F662B8;   // 0x0000000141F662B8
extern void* g_0000000141E0F860;   // 0x0000000141E0F860
extern void* g_0000000141F662D8;   // 0x0000000141F662D8
extern void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
extern void* g_0000000141F66318;   // 0x0000000141F66318
extern void* g_0000000141E0F8A0;   // 0x0000000141E0F8A0
extern void* g_0000000141F66400;   // 0x0000000141F66400
extern void* g_0000000141E0F830;   // 0x0000000141E0F830
extern void* g_0000000141F66410;   // 0x0000000141F66410
extern void* g_0000000141E0F880;   // 0x0000000141E0F880
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66280;   // 0x0000000141F66280
extern void* g_0000000141E0F8B0;   // 0x0000000141E0F8B0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F662D0;   // 0x0000000141F662D0
extern void* g_0000000141E0F888;   // 0x0000000141E0F888
extern void* g_0000000141F66330;   // 0x0000000141F66330
extern void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
extern void* g_0000000141F66438;   // 0x0000000141F66438
extern void* g_0000000141E0F840;   // 0x0000000141E0F840
extern void* g_0000000141F664A8;   // 0x0000000141F664A8
extern void* g_0000000141E0F870;   // 0x0000000141E0F870
extern void* g_0000000141F66468;   // 0x0000000141F66468
extern void* g_0000000141E0F940;   // 0x0000000141E0F940
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F662E8;   // 0x0000000141F662E8
extern void* g_0000000141E0F920;   // 0x0000000141E0F920
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66258;   // 0x0000000141F66258
extern void* g_0000000141E0F930;   // 0x0000000141E0F930
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66368;   // 0x0000000141F66368
extern void* g_0000000141E0F818;   // 0x0000000141E0F818
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66490;   // 0x0000000141F66490
extern void* g_0000000141E0F838;   // 0x0000000141E0F838
extern void* g_0000000141F66298;   // 0x0000000141F66298
extern void* g_0000000141E0F878;   // 0x0000000141E0F878
extern void* g_0000000141F663B0;   // 0x0000000141F663B0
extern void* g_0000000141F66420;   // 0x0000000141F66420
extern void* g_0000000141E0F900;   // 0x0000000141E0F900
extern void* g_0000000141F66358;   // 0x0000000141F66358
extern void* g_0000000141E0F810;   // 0x0000000141E0F810
extern void* g_0000000141F66498;   // 0x0000000141F66498
extern void* g_0000000141E0F820;   // 0x0000000141E0F820
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66448;   // 0x0000000141F66448
extern void* g_0000000141E0F858;   // 0x0000000141E0F858
extern void* g_0000000141F66460;   // 0x0000000141F66460
extern void* g_0000000141E0F8F8;   // 0x0000000141E0F8F8
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F662C8;   // 0x0000000141F662C8

// 0x0000000141173850
void sub_0000000141173850()
{
    if (g_0000000141E0F8C8)
        ((Deletable_141173850*)g_0000000141E0F8C8)->DeletingDestructor(1);
    if (g_0000000141F66290)
        ((Deletable_141173850*)g_0000000141F66290)->DeletingDestructor(1);
    if (g_0000000141E0F848)
        ((Deletable_141173850*)g_0000000141E0F848)->DeletingDestructor(1);
    if (g_0000000141F66348)
        ((Deletable_141173850*)g_0000000141F66348)->DeletingDestructor(1);
    if (g_0000000141E0F8E0)
        ((Deletable_141173850*)g_0000000141E0F8E0)->DeletingDestructor(1);
    if (g_0000000141F66488)
        ((Deletable_141173850*)g_0000000141F66488)->DeletingDestructor(1);
    if (g_0000000141E0F918)
        ((Deletable_141173850*)g_0000000141E0F918)->DeletingDestructor(1);
    if (g_0000000141F663B8)
        ((Deletable_141173850*)g_0000000141F663B8)->DeletingDestructor(1);
    if (g_0000000141E0F938)
        ((Deletable_141173850*)g_0000000141E0F938)->DeletingDestructor(1);
    if (g_0000000141F663E8)
        ((Deletable_141173850*)g_0000000141F663E8)->DeletingDestructor(1);
    if (g_0000000141E0F8D0)
        ((Deletable_141173850*)g_0000000141E0F8D0)->DeletingDestructor(1);
    if (g_0000000141F662F0)
        ((Deletable_141173850*)g_0000000141F662F0)->DeletingDestructor(1);
    if (g_0000000141E0F8E8)
        ((Deletable_141173850*)g_0000000141E0F8E8)->DeletingDestructor(1);
    if (g_0000000141F66270)
        ((Deletable_141173850*)g_0000000141F66270)->DeletingDestructor(1);
    if (g_0000000141E0F8F0)
        ((Deletable_141173850*)g_0000000141E0F8F0)->DeletingDestructor(1);
    if (g_0000000141F662A8)
        ((Deletable_141173850*)g_0000000141F662A8)->DeletingDestructor(1);
    if (g_0000000141E0F8B8)
        ((Deletable_141173850*)g_0000000141E0F8B8)->DeletingDestructor(1);
    if (g_0000000141F66478)
        ((Deletable_141173850*)g_0000000141F66478)->DeletingDestructor(1);
    if (g_0000000141E0F868)
        ((Deletable_141173850*)g_0000000141E0F868)->DeletingDestructor(1);
    if (g_0000000141F66458)
        ((Deletable_141173850*)g_0000000141F66458)->DeletingDestructor(1);
    if (g_0000000141E0F850)
        ((Deletable_141173850*)g_0000000141E0F850)->DeletingDestructor(1);
    if (g_0000000141F66408)
        ((Deletable_141173850*)g_0000000141F66408)->DeletingDestructor(1);
    if (g_0000000141E0F928)
        ((Deletable_141173850*)g_0000000141E0F928)->DeletingDestructor(1);
    if (g_0000000141F66390)
        ((Deletable_141173850*)g_0000000141F66390)->DeletingDestructor(1);
    if (g_0000000141E0F898)
        ((Deletable_141173850*)g_0000000141E0F898)->DeletingDestructor(1);
    if (g_0000000141F66278)
        ((Deletable_141173850*)g_0000000141F66278)->DeletingDestructor(1);
    if (g_0000000141E0F908)
        ((Deletable_141173850*)g_0000000141E0F908)->DeletingDestructor(1);
    if (g_0000000141F663F0)
        ((Deletable_141173850*)g_0000000141F663F0)->DeletingDestructor(1);
    if (g_0000000141E0F828)
        ((Deletable_141173850*)g_0000000141E0F828)->DeletingDestructor(1);
    if (g_0000000141F66380)
        ((Deletable_141173850*)g_0000000141F66380)->DeletingDestructor(1);
    if (g_0000000141E0F8A8)
        ((Deletable_141173850*)g_0000000141E0F8A8)->DeletingDestructor(1);
    if (g_0000000141F66268)
        ((Deletable_141173850*)g_0000000141F66268)->DeletingDestructor(1);
    if (g_0000000141E0F890)
        ((Deletable_141173850*)g_0000000141E0F890)->DeletingDestructor(1);
    if (g_0000000141F664B8)
        ((Deletable_141173850*)g_0000000141F664B8)->DeletingDestructor(1);
    if (g_0000000141E0F910)
        ((Deletable_141173850*)g_0000000141E0F910)->DeletingDestructor(1);
    if (g_0000000141F662B8)
        ((Deletable_141173850*)g_0000000141F662B8)->DeletingDestructor(1);
    if (g_0000000141E0F860)
        ((Deletable_141173850*)g_0000000141E0F860)->DeletingDestructor(1);
    if (g_0000000141F662D8)
        ((Deletable_141173850*)g_0000000141F662D8)->DeletingDestructor(1);
    if (g_0000000141E0F8C0)
        ((Deletable_141173850*)g_0000000141E0F8C0)->DeletingDestructor(1);
    if (g_0000000141F66318)
        ((Deletable_141173850*)g_0000000141F66318)->DeletingDestructor(1);
    if (g_0000000141E0F8A0)
        ((Deletable_141173850*)g_0000000141E0F8A0)->DeletingDestructor(1);
    if (g_0000000141F66400)
        ((Deletable_141173850*)g_0000000141F66400)->DeletingDestructor(1);
    if (g_0000000141E0F830)
        ((Deletable_141173850*)g_0000000141E0F830)->DeletingDestructor(1);
    if (g_0000000141F66410)
        ((Deletable_141173850*)g_0000000141F66410)->DeletingDestructor(1);
    if (g_0000000141E0F880)
        ((Deletable_141173850*)g_0000000141E0F880)->DeletingDestructor(1);
    if (g_0000000141F66280)
        ((Deletable_141173850*)g_0000000141F66280)->DeletingDestructor(1);
    if (g_0000000141E0F8B0)
        ((Deletable_141173850*)g_0000000141E0F8B0)->DeletingDestructor(1);
    if (g_0000000141F662D0)
        ((Deletable_141173850*)g_0000000141F662D0)->DeletingDestructor(1);
    if (g_0000000141E0F888)
        ((Deletable_141173850*)g_0000000141E0F888)->DeletingDestructor(1);
    if (g_0000000141F66330)
        ((Deletable_141173850*)g_0000000141F66330)->DeletingDestructor(1);
    if (g_0000000141E0F8D8)
        ((Deletable_141173850*)g_0000000141E0F8D8)->DeletingDestructor(1);
    if (g_0000000141F66438)
        ((Deletable_141173850*)g_0000000141F66438)->DeletingDestructor(1);
    if (g_0000000141E0F840)
        ((Deletable_141173850*)g_0000000141E0F840)->DeletingDestructor(1);
    if (g_0000000141F664A8)
        ((Deletable_141173850*)g_0000000141F664A8)->DeletingDestructor(1);
    if (g_0000000141E0F870)
        ((Deletable_141173850*)g_0000000141E0F870)->DeletingDestructor(1);
    if (g_0000000141F66468)
        ((Deletable_141173850*)g_0000000141F66468)->DeletingDestructor(1);
    if (g_0000000141E0F940)
        ((Deletable_141173850*)g_0000000141E0F940)->DeletingDestructor(1);
    if (g_0000000141F662E8)
        ((Deletable_141173850*)g_0000000141F662E8)->DeletingDestructor(1);
    if (g_0000000141E0F920)
        ((Deletable_141173850*)g_0000000141E0F920)->DeletingDestructor(1);
    if (g_0000000141F66258)
        ((Deletable_141173850*)g_0000000141F66258)->DeletingDestructor(1);
    if (g_0000000141E0F930)
        ((Deletable_141173850*)g_0000000141E0F930)->DeletingDestructor(1);
    if (g_0000000141F66368)
        ((Deletable_141173850*)g_0000000141F66368)->DeletingDestructor(1);
    if (g_0000000141E0F818)
        ((Deletable_141173850*)g_0000000141E0F818)->DeletingDestructor(1);
    if (g_0000000141F66490)
        ((Deletable_141173850*)g_0000000141F66490)->DeletingDestructor(1);
    if (g_0000000141E0F838)
        ((Deletable_141173850*)g_0000000141E0F838)->DeletingDestructor(1);
    if (g_0000000141F66298)
        ((Deletable_141173850*)g_0000000141F66298)->DeletingDestructor(1);
    if (g_0000000141E0F878)
        ((Deletable_141173850*)g_0000000141E0F878)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F663B0)
            pAllocator->Free(g_0000000141F663B0);
    }
    if (g_0000000141F66420)
        ((Deletable_141173850*)g_0000000141F66420)->DeletingDestructor(1);
    if (g_0000000141E0F900)
        ((Deletable_141173850*)g_0000000141E0F900)->DeletingDestructor(1);
    if (g_0000000141F66358)
        ((Deletable_141173850*)g_0000000141F66358)->DeletingDestructor(1);
    if (g_0000000141E0F810)
        ((Deletable_141173850*)g_0000000141E0F810)->DeletingDestructor(1);
    if (g_0000000141F66498)
        ((Deletable_141173850*)g_0000000141F66498)->DeletingDestructor(1);
    if (g_0000000141E0F820)
        ((Deletable_141173850*)g_0000000141E0F820)->DeletingDestructor(1);
    if (g_0000000141F66448)
        ((Deletable_141173850*)g_0000000141F66448)->DeletingDestructor(1);
    if (g_0000000141E0F858)
        ((Deletable_141173850*)g_0000000141E0F858)->DeletingDestructor(1);
    if (g_0000000141F66460)
        ((Deletable_141173850*)g_0000000141F66460)->DeletingDestructor(1);
    if (g_0000000141E0F8F8)
        ((Deletable_141173850*)g_0000000141E0F8F8)->DeletingDestructor(1);
    if (g_0000000141F662C8)
        ((Deletable_141173850*)g_0000000141F662C8)->DeletingDestructor(1);
}
