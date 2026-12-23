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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_0000000141E0F8C8;   // 0x0000000141E0F8C8
extern void* AccountId_reflection_;   // 0x0000000141F66290
extern void* g_0000000141E0F848;   // 0x0000000141E0F848
extern void* AccountLicense_reflection_;   // 0x0000000141F66348
extern void* g_0000000141E0F8E0;   // 0x0000000141E0F8E0
extern void* GameAccountHandle_reflection_;   // 0x0000000141F66488
extern void* g_0000000141E0F918;   // 0x0000000141E0F918
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountReference_reflection_;   // 0x0000000141F663B8
extern void* Identity_default_instance_;   // 0x0000000141E0F938
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* Identity_reflection_;   // 0x0000000141F663E8
extern void* g_0000000141E0F8D0;   // 0x0000000141E0F8D0
extern void* ProgramTag_reflection_;   // 0x0000000141F662F0
extern void* g_0000000141E0F8E8;   // 0x0000000141E0F8E8
extern void* RegionTag_reflection_;   // 0x0000000141F66270
extern void* g_0000000141E0F8F0;   // 0x0000000141E0F8F0
extern void* AccountFieldTags_reflection_;   // 0x0000000141F662A8
extern void* g_0000000141E0F8B8;   // 0x0000000141E0F8B8
extern void* GameAccountFieldTags_reflection_;   // 0x0000000141F66478
extern void* g_0000000141E0F868;   // 0x0000000141E0F868
extern void* AccountFieldOptions_reflection_;   // 0x0000000141F66458
extern void* g_0000000141E0F850;   // 0x0000000141E0F850
extern void* GameAccountFieldOptions_reflection_;   // 0x0000000141F66408
extern void* g_0000000141E0F928;   // 0x0000000141E0F928
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* SubscriberReference_reflection_;   // 0x0000000141F66390
extern void* g_0000000141E0F898;   // 0x0000000141E0F898
extern void* OptIns_reflection_;   // 0x0000000141F66278
extern void* g_0000000141E0F908;   // 0x0000000141E0F908
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountLevelInfo_reflection_;   // 0x0000000141F663F0
extern void* g_0000000141E0F828;   // 0x0000000141E0F828
extern void* PrivacyInfo_reflection_;   // 0x0000000141F66380
extern void* ParentalControlInfo_default_instance_;   // 0x0000000141E0F8A8
extern void* ParentalControlInfo_reflection_;   // 0x0000000141F66268
extern void* PlayScheduleRestriction_default_instance_;   // 0x0000000141E0F890
extern void* PlayScheduleRestriction_reflection_;   // 0x0000000141F664B8
extern void* GameLevelInfo_default_instance_;   // 0x0000000141E0F910
extern void* GameLevelInfo_reflection_;   // 0x0000000141F662B8
extern void* g_0000000141E0F860;   // 0x0000000141E0F860
extern void* GameTimeInfo_reflection_;   // 0x0000000141F662D8
extern void* g_0000000141E0F8C0;   // 0x0000000141E0F8C0
extern void* GameTimeRemainingInfo_reflection_;   // 0x0000000141F66318
extern void* g_0000000141E0F8A0;   // 0x0000000141E0F8A0
extern void* GameStatus_reflection_;   // 0x0000000141F66400
extern void* RAFInfo_default_instance_;   // 0x0000000141E0F830
extern void* RAFInfo_reflection_;   // 0x0000000141F66410
extern void* g_0000000141E0F880;   // 0x0000000141E0F880
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* GameSessionInfo_reflection_;   // 0x0000000141F66280
extern void* g_0000000141E0F8B0;   // 0x0000000141E0F8B0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* GameSessionUpdateInfo_reflection_;   // 0x0000000141F662D0
extern void* g_0000000141E0F888;   // 0x0000000141E0F888
extern void* GameSessionLocation_reflection_;   // 0x0000000141F66330
extern void* g_0000000141E0F8D8;   // 0x0000000141E0F8D8
extern void* CAIS_reflection_;   // 0x0000000141F66438
extern void* g_0000000141E0F840;   // 0x0000000141E0F840
extern void* GameAccountList_reflection_;   // 0x0000000141F664A8
extern void* g_0000000141E0F870;   // 0x0000000141E0F870
extern void* SecurityStatus_reflection_;   // 0x0000000141F66468
extern void* g_0000000141E0F940;   // 0x0000000141E0F940
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountState_reflection_;   // 0x0000000141F662E8
extern void* g_0000000141E0F920;   // 0x0000000141E0F920
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountStateTagged_reflection_;   // 0x0000000141F66258
extern void* g_0000000141E0F930;   // 0x0000000141E0F930
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* GameAccountState_reflection_;   // 0x0000000141F66368
extern void* g_0000000141E0F818;   // 0x0000000141E0F818
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* GameAccountStateTagged_reflection_;   // 0x0000000141F66490
extern void* AuthorizedData_default_instance_;   // 0x0000000141E0F838
extern void* AuthorizedData_reflection_;   // 0x0000000141F66298
extern void* g_0000000141E0F878;   // 0x0000000141E0F878
extern void* g_0000000141F663B0;   // 0x0000000141F663B0
extern void* IgrId_reflection_;   // 0x0000000141F66420
extern void* IgrAddress_default_instance_;   // 0x0000000141E0F900
extern void* IgrAddress_reflection_;   // 0x0000000141F66358
extern void* g_0000000141E0F810;   // 0x0000000141E0F810
extern void* AccountPrivacySetting_reflection_;   // 0x0000000141F66498
extern void* g_0000000141E0F820;   // 0x0000000141E0F820
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountInfo_reflection_;   // 0x0000000141F66448
extern void* g_0000000141E0F858;   // 0x0000000141E0F858
extern void* RestrictionStatus_reflection_;   // 0x0000000141F66460
extern void* g_0000000141E0F8F8;   // 0x0000000141E0F8F8
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* AccountPlatformRestrictionInfo_reflection_;   // 0x0000000141F662C8

// 0x0000000141173850
void sub_0000000141173850()
{
    if (g_0000000141E0F8C8)
        ((Deletable_141173850*)g_0000000141E0F8C8)->DeletingDestructor(1);
    if (AccountId_reflection_)
        ((Deletable_141173850*)AccountId_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F848)
        ((Deletable_141173850*)g_0000000141E0F848)->DeletingDestructor(1);
    if (AccountLicense_reflection_)
        ((Deletable_141173850*)AccountLicense_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8E0)
        ((Deletable_141173850*)g_0000000141E0F8E0)->DeletingDestructor(1);
    if (GameAccountHandle_reflection_)
        ((Deletable_141173850*)GameAccountHandle_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F918)
        ((Deletable_141173850*)g_0000000141E0F918)->DeletingDestructor(1);
    if (AccountReference_reflection_)
        ((Deletable_141173850*)AccountReference_reflection_)->DeletingDestructor(1);
    if (Identity_default_instance_)
        ((Deletable_141173850*)Identity_default_instance_)->DeletingDestructor(1);
    if (Identity_reflection_)
        ((Deletable_141173850*)Identity_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8D0)
        ((Deletable_141173850*)g_0000000141E0F8D0)->DeletingDestructor(1);
    if (ProgramTag_reflection_)
        ((Deletable_141173850*)ProgramTag_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8E8)
        ((Deletable_141173850*)g_0000000141E0F8E8)->DeletingDestructor(1);
    if (RegionTag_reflection_)
        ((Deletable_141173850*)RegionTag_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8F0)
        ((Deletable_141173850*)g_0000000141E0F8F0)->DeletingDestructor(1);
    if (AccountFieldTags_reflection_)
        ((Deletable_141173850*)AccountFieldTags_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8B8)
        ((Deletable_141173850*)g_0000000141E0F8B8)->DeletingDestructor(1);
    if (GameAccountFieldTags_reflection_)
        ((Deletable_141173850*)GameAccountFieldTags_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F868)
        ((Deletable_141173850*)g_0000000141E0F868)->DeletingDestructor(1);
    if (AccountFieldOptions_reflection_)
        ((Deletable_141173850*)AccountFieldOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F850)
        ((Deletable_141173850*)g_0000000141E0F850)->DeletingDestructor(1);
    if (GameAccountFieldOptions_reflection_)
        ((Deletable_141173850*)GameAccountFieldOptions_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F928)
        ((Deletable_141173850*)g_0000000141E0F928)->DeletingDestructor(1);
    if (SubscriberReference_reflection_)
        ((Deletable_141173850*)SubscriberReference_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F898)
        ((Deletable_141173850*)g_0000000141E0F898)->DeletingDestructor(1);
    if (OptIns_reflection_)
        ((Deletable_141173850*)OptIns_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F908)
        ((Deletable_141173850*)g_0000000141E0F908)->DeletingDestructor(1);
    if (AccountLevelInfo_reflection_)
        ((Deletable_141173850*)AccountLevelInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F828)
        ((Deletable_141173850*)g_0000000141E0F828)->DeletingDestructor(1);
    if (PrivacyInfo_reflection_)
        ((Deletable_141173850*)PrivacyInfo_reflection_)->DeletingDestructor(1);
    if (ParentalControlInfo_default_instance_)
        ((Deletable_141173850*)ParentalControlInfo_default_instance_)->DeletingDestructor(1);
    if (ParentalControlInfo_reflection_)
        ((Deletable_141173850*)ParentalControlInfo_reflection_)->DeletingDestructor(1);
    if (PlayScheduleRestriction_default_instance_)
        ((Deletable_141173850*)PlayScheduleRestriction_default_instance_)->DeletingDestructor(1);
    if (PlayScheduleRestriction_reflection_)
        ((Deletable_141173850*)PlayScheduleRestriction_reflection_)->DeletingDestructor(1);
    if (GameLevelInfo_default_instance_)
        ((Deletable_141173850*)GameLevelInfo_default_instance_)->DeletingDestructor(1);
    if (GameLevelInfo_reflection_)
        ((Deletable_141173850*)GameLevelInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F860)
        ((Deletable_141173850*)g_0000000141E0F860)->DeletingDestructor(1);
    if (GameTimeInfo_reflection_)
        ((Deletable_141173850*)GameTimeInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8C0)
        ((Deletable_141173850*)g_0000000141E0F8C0)->DeletingDestructor(1);
    if (GameTimeRemainingInfo_reflection_)
        ((Deletable_141173850*)GameTimeRemainingInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8A0)
        ((Deletable_141173850*)g_0000000141E0F8A0)->DeletingDestructor(1);
    if (GameStatus_reflection_)
        ((Deletable_141173850*)GameStatus_reflection_)->DeletingDestructor(1);
    if (RAFInfo_default_instance_)
        ((Deletable_141173850*)RAFInfo_default_instance_)->DeletingDestructor(1);
    if (RAFInfo_reflection_)
        ((Deletable_141173850*)RAFInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F880)
        ((Deletable_141173850*)g_0000000141E0F880)->DeletingDestructor(1);
    if (GameSessionInfo_reflection_)
        ((Deletable_141173850*)GameSessionInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8B0)
        ((Deletable_141173850*)g_0000000141E0F8B0)->DeletingDestructor(1);
    if (GameSessionUpdateInfo_reflection_)
        ((Deletable_141173850*)GameSessionUpdateInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F888)
        ((Deletable_141173850*)g_0000000141E0F888)->DeletingDestructor(1);
    if (GameSessionLocation_reflection_)
        ((Deletable_141173850*)GameSessionLocation_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8D8)
        ((Deletable_141173850*)g_0000000141E0F8D8)->DeletingDestructor(1);
    if (CAIS_reflection_)
        ((Deletable_141173850*)CAIS_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F840)
        ((Deletable_141173850*)g_0000000141E0F840)->DeletingDestructor(1);
    if (GameAccountList_reflection_)
        ((Deletable_141173850*)GameAccountList_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F870)
        ((Deletable_141173850*)g_0000000141E0F870)->DeletingDestructor(1);
    if (SecurityStatus_reflection_)
        ((Deletable_141173850*)SecurityStatus_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F940)
        ((Deletable_141173850*)g_0000000141E0F940)->DeletingDestructor(1);
    if (AccountState_reflection_)
        ((Deletable_141173850*)AccountState_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F920)
        ((Deletable_141173850*)g_0000000141E0F920)->DeletingDestructor(1);
    if (AccountStateTagged_reflection_)
        ((Deletable_141173850*)AccountStateTagged_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F930)
        ((Deletable_141173850*)g_0000000141E0F930)->DeletingDestructor(1);
    if (GameAccountState_reflection_)
        ((Deletable_141173850*)GameAccountState_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F818)
        ((Deletable_141173850*)g_0000000141E0F818)->DeletingDestructor(1);
    if (GameAccountStateTagged_reflection_)
        ((Deletable_141173850*)GameAccountStateTagged_reflection_)->DeletingDestructor(1);
    if (AuthorizedData_default_instance_)
        ((Deletable_141173850*)AuthorizedData_default_instance_)->DeletingDestructor(1);
    if (AuthorizedData_reflection_)
        ((Deletable_141173850*)AuthorizedData_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F878)
        ((Deletable_141173850*)g_0000000141E0F878)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F663B0)
            pAllocator->Free(g_0000000141F663B0);
    }
    if (IgrId_reflection_)
        ((Deletable_141173850*)IgrId_reflection_)->DeletingDestructor(1);
    if (IgrAddress_default_instance_)
        ((Deletable_141173850*)IgrAddress_default_instance_)->DeletingDestructor(1);
    if (IgrAddress_reflection_)
        ((Deletable_141173850*)IgrAddress_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F810)
        ((Deletable_141173850*)g_0000000141E0F810)->DeletingDestructor(1);
    if (AccountPrivacySetting_reflection_)
        ((Deletable_141173850*)AccountPrivacySetting_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F820)
        ((Deletable_141173850*)g_0000000141E0F820)->DeletingDestructor(1);
    if (AccountInfo_reflection_)
        ((Deletable_141173850*)AccountInfo_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F858)
        ((Deletable_141173850*)g_0000000141E0F858)->DeletingDestructor(1);
    if (RestrictionStatus_reflection_)
        ((Deletable_141173850*)RestrictionStatus_reflection_)->DeletingDestructor(1);
    if (g_0000000141E0F8F8)
        ((Deletable_141173850*)g_0000000141E0F8F8)->DeletingDestructor(1);
    if (AccountPlatformRestrictionInfo_reflection_)
        ((Deletable_141173850*)AccountPlatformRestrictionInfo_reflection_)->DeletingDestructor(1);
}
