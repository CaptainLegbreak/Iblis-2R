// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1410EF3A0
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_0000000141D206D8;   // 0x0000000141D206D8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountId_reflection_;   // 0x0000000141E77020
extern void* g_0000000141D20670;   // 0x0000000141D20670
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLicense_reflection_;   // 0x0000000141E770D8
extern void* g_0000000141D206E8;   // 0x0000000141D206E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountHandle_reflection_;   // 0x0000000141E77218
extern void* g_0000000141D20650;   // 0x0000000141D20650
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountReference_reflection_;   // 0x0000000141E77148
extern void* Identity_default_instance_;   // 0x0000000141D20718
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141E77178
extern void* g_0000000141D206E0;   // 0x0000000141D206E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProgramTag_reflection_;   // 0x0000000141E77080
extern void* g_0000000141D20700;   // 0x0000000141D20700
extern const ::google::protobuf::internal::GeneratedMessageReflection* RegionTag_reflection_;   // 0x0000000141E77000
extern void* g_0000000141D206F8;   // 0x0000000141D206F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldTags_reflection_;   // 0x0000000141E77038
extern void* g_0000000141D206B8;   // 0x0000000141D206B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldTags_reflection_;   // 0x0000000141E77208
extern void* g_0000000141D20680;   // 0x0000000141D20680
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountFieldOptions_reflection_;   // 0x0000000141E771E8
extern void* g_0000000141D20668;   // 0x0000000141D20668
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountFieldOptions_reflection_;   // 0x0000000141E77198
extern void* g_0000000141D20638;   // 0x0000000141D20638
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscriberReference_reflection_;   // 0x0000000141E77120
extern void* g_0000000141D20690;   // 0x0000000141D20690
extern const ::google::protobuf::internal::GeneratedMessageReflection* OptIns_reflection_;   // 0x0000000141E77008
extern void* g_0000000141D206D0;   // 0x0000000141D206D0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountLevelInfo_reflection_;   // 0x0000000141E77180
extern void* g_0000000141D205F8;   // 0x0000000141D205F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* PrivacyInfo_reflection_;   // 0x0000000141E77110
extern void* ParentalControlInfo_default_instance_;   // 0x0000000141D206A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ParentalControlInfo_reflection_;   // 0x0000000141E76FF8
extern void* PlayScheduleRestriction_default_instance_;   // 0x0000000141D20658
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayScheduleRestriction_reflection_;   // 0x0000000141E77248
extern void* GameLevelInfo_default_instance_;   // 0x0000000141D20708
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameLevelInfo_reflection_;   // 0x0000000141E77048
extern void* g_0000000141D20688;   // 0x0000000141D20688
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeInfo_reflection_;   // 0x0000000141E77068
extern void* g_0000000141D206B0;   // 0x0000000141D206B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameTimeRemainingInfo_reflection_;   // 0x0000000141E770A8
extern void* g_0000000141D20698;   // 0x0000000141D20698
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStatus_reflection_;   // 0x0000000141E77190
extern void* RAFInfo_default_instance_;   // 0x0000000141D20610
extern const ::google::protobuf::internal::GeneratedMessageReflection* RAFInfo_reflection_;   // 0x0000000141E771A0
extern void* g_0000000141D20630;   // 0x0000000141D20630
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionInfo_reflection_;   // 0x0000000141E77010
extern void* g_0000000141D206A0;   // 0x0000000141D206A0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionUpdateInfo_reflection_;   // 0x0000000141E77060
extern void* g_0000000141D20628;   // 0x0000000141D20628
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameSessionLocation_reflection_;   // 0x0000000141E770C0
extern void* g_0000000141D206F0;   // 0x0000000141D206F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* CAIS_reflection_;   // 0x0000000141E771C8
extern void* g_0000000141D20660;   // 0x0000000141D20660
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountList_reflection_;   // 0x0000000141E77238
extern void* g_0000000141D20618;   // 0x0000000141D20618
extern const ::google::protobuf::internal::GeneratedMessageReflection* SecurityStatus_reflection_;   // 0x0000000141E771F8
extern void* g_0000000141D20710;   // 0x0000000141D20710
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountState_reflection_;   // 0x0000000141E77078
extern void* g_0000000141D20648;   // 0x0000000141D20648
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountStateTagged_reflection_;   // 0x0000000141E76FE8
extern void* g_0000000141D20640;   // 0x0000000141D20640
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountState_reflection_;   // 0x0000000141E770F8
extern void* g_0000000141D205E8;   // 0x0000000141D205E8
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountStateTagged_reflection_;   // 0x0000000141E77220
extern void* AuthorizedData_default_instance_;   // 0x0000000141D20608
extern const ::google::protobuf::internal::GeneratedMessageReflection* AuthorizedData_reflection_;   // 0x0000000141E77028
extern void* g_0000000141D20620;   // 0x0000000141D20620
extern void* g_0000000141E77140;   // 0x0000000141E77140
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrId_reflection_;   // 0x0000000141E771B0
extern void* IgrAddress_default_instance_;   // 0x0000000141D206C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrAddress_reflection_;   // 0x0000000141E770E8
extern void* g_0000000141D205F0;   // 0x0000000141D205F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPrivacySetting_reflection_;   // 0x0000000141E77228
extern void* g_0000000141D20600;   // 0x0000000141D20600
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountInfo_reflection_;   // 0x0000000141E771D8
extern void* g_0000000141D20678;   // 0x0000000141D20678
extern const ::google::protobuf::internal::GeneratedMessageReflection* RestrictionStatus_reflection_;   // 0x0000000141E771F0
extern void* g_0000000141D206C8;   // 0x0000000141D206C8
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccountPlatformRestrictionInfo_reflection_;   // 0x0000000141E77058

// 0x00000001410EF3A0
void sub_00000001410EF3A0()
{
    if (g_0000000141D206D8)
        ((Deletable_1410EF3A0*)g_0000000141D206D8)->DeletingDestructor(1);
    if ((void*)AccountId_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountId_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20670)
        ((Deletable_1410EF3A0*)g_0000000141D20670)->DeletingDestructor(1);
    if ((void*)AccountLicense_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountLicense_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206E8)
        ((Deletable_1410EF3A0*)g_0000000141D206E8)->DeletingDestructor(1);
    if ((void*)GameAccountHandle_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountHandle_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20650)
        ((Deletable_1410EF3A0*)g_0000000141D20650)->DeletingDestructor(1);
    if ((void*)AccountReference_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountReference_reflection_))->DeletingDestructor(1);
    if (Identity_default_instance_)
        ((Deletable_1410EF3A0*)Identity_default_instance_)->DeletingDestructor(1);
    if ((void*)Identity_reflection_)
        ((Deletable_1410EF3A0*)((void*)Identity_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206E0)
        ((Deletable_1410EF3A0*)g_0000000141D206E0)->DeletingDestructor(1);
    if ((void*)ProgramTag_reflection_)
        ((Deletable_1410EF3A0*)((void*)ProgramTag_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20700)
        ((Deletable_1410EF3A0*)g_0000000141D20700)->DeletingDestructor(1);
    if ((void*)RegionTag_reflection_)
        ((Deletable_1410EF3A0*)((void*)RegionTag_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206F8)
        ((Deletable_1410EF3A0*)g_0000000141D206F8)->DeletingDestructor(1);
    if ((void*)AccountFieldTags_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountFieldTags_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206B8)
        ((Deletable_1410EF3A0*)g_0000000141D206B8)->DeletingDestructor(1);
    if ((void*)GameAccountFieldTags_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountFieldTags_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20680)
        ((Deletable_1410EF3A0*)g_0000000141D20680)->DeletingDestructor(1);
    if ((void*)AccountFieldOptions_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountFieldOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20668)
        ((Deletable_1410EF3A0*)g_0000000141D20668)->DeletingDestructor(1);
    if ((void*)GameAccountFieldOptions_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountFieldOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20638)
        ((Deletable_1410EF3A0*)g_0000000141D20638)->DeletingDestructor(1);
    if ((void*)SubscriberReference_reflection_)
        ((Deletable_1410EF3A0*)((void*)SubscriberReference_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20690)
        ((Deletable_1410EF3A0*)g_0000000141D20690)->DeletingDestructor(1);
    if ((void*)OptIns_reflection_)
        ((Deletable_1410EF3A0*)((void*)OptIns_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206D0)
        ((Deletable_1410EF3A0*)g_0000000141D206D0)->DeletingDestructor(1);
    if ((void*)AccountLevelInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountLevelInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D205F8)
        ((Deletable_1410EF3A0*)g_0000000141D205F8)->DeletingDestructor(1);
    if ((void*)PrivacyInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)PrivacyInfo_reflection_))->DeletingDestructor(1);
    if (ParentalControlInfo_default_instance_)
        ((Deletable_1410EF3A0*)ParentalControlInfo_default_instance_)->DeletingDestructor(1);
    if ((void*)ParentalControlInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)ParentalControlInfo_reflection_))->DeletingDestructor(1);
    if (PlayScheduleRestriction_default_instance_)
        ((Deletable_1410EF3A0*)PlayScheduleRestriction_default_instance_)->DeletingDestructor(1);
    if ((void*)PlayScheduleRestriction_reflection_)
        ((Deletable_1410EF3A0*)((void*)PlayScheduleRestriction_reflection_))->DeletingDestructor(1);
    if (GameLevelInfo_default_instance_)
        ((Deletable_1410EF3A0*)GameLevelInfo_default_instance_)->DeletingDestructor(1);
    if ((void*)GameLevelInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameLevelInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20688)
        ((Deletable_1410EF3A0*)g_0000000141D20688)->DeletingDestructor(1);
    if ((void*)GameTimeInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameTimeInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206B0)
        ((Deletable_1410EF3A0*)g_0000000141D206B0)->DeletingDestructor(1);
    if ((void*)GameTimeRemainingInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameTimeRemainingInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20698)
        ((Deletable_1410EF3A0*)g_0000000141D20698)->DeletingDestructor(1);
    if ((void*)GameStatus_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameStatus_reflection_))->DeletingDestructor(1);
    if (RAFInfo_default_instance_)
        ((Deletable_1410EF3A0*)RAFInfo_default_instance_)->DeletingDestructor(1);
    if ((void*)RAFInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)RAFInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20630)
        ((Deletable_1410EF3A0*)g_0000000141D20630)->DeletingDestructor(1);
    if ((void*)GameSessionInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameSessionInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206A0)
        ((Deletable_1410EF3A0*)g_0000000141D206A0)->DeletingDestructor(1);
    if ((void*)GameSessionUpdateInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameSessionUpdateInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20628)
        ((Deletable_1410EF3A0*)g_0000000141D20628)->DeletingDestructor(1);
    if ((void*)GameSessionLocation_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameSessionLocation_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206F0)
        ((Deletable_1410EF3A0*)g_0000000141D206F0)->DeletingDestructor(1);
    if ((void*)CAIS_reflection_)
        ((Deletable_1410EF3A0*)((void*)CAIS_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20660)
        ((Deletable_1410EF3A0*)g_0000000141D20660)->DeletingDestructor(1);
    if ((void*)GameAccountList_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountList_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20618)
        ((Deletable_1410EF3A0*)g_0000000141D20618)->DeletingDestructor(1);
    if ((void*)SecurityStatus_reflection_)
        ((Deletable_1410EF3A0*)((void*)SecurityStatus_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20710)
        ((Deletable_1410EF3A0*)g_0000000141D20710)->DeletingDestructor(1);
    if ((void*)AccountState_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountState_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20648)
        ((Deletable_1410EF3A0*)g_0000000141D20648)->DeletingDestructor(1);
    if ((void*)AccountStateTagged_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountStateTagged_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20640)
        ((Deletable_1410EF3A0*)g_0000000141D20640)->DeletingDestructor(1);
    if ((void*)GameAccountState_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountState_reflection_))->DeletingDestructor(1);
    if (g_0000000141D205E8)
        ((Deletable_1410EF3A0*)g_0000000141D205E8)->DeletingDestructor(1);
    if ((void*)GameAccountStateTagged_reflection_)
        ((Deletable_1410EF3A0*)((void*)GameAccountStateTagged_reflection_))->DeletingDestructor(1);
    if (AuthorizedData_default_instance_)
        ((Deletable_1410EF3A0*)AuthorizedData_default_instance_)->DeletingDestructor(1);
    if ((void*)AuthorizedData_reflection_)
        ((Deletable_1410EF3A0*)((void*)AuthorizedData_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20620)
        ((Deletable_1410EF3A0*)g_0000000141D20620)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E77140)
            pAllocator->Free(g_0000000141E77140);
    }
    if ((void*)IgrId_reflection_)
        ((Deletable_1410EF3A0*)((void*)IgrId_reflection_))->DeletingDestructor(1);
    if (IgrAddress_default_instance_)
        ((Deletable_1410EF3A0*)IgrAddress_default_instance_)->DeletingDestructor(1);
    if ((void*)IgrAddress_reflection_)
        ((Deletable_1410EF3A0*)((void*)IgrAddress_reflection_))->DeletingDestructor(1);
    if (g_0000000141D205F0)
        ((Deletable_1410EF3A0*)g_0000000141D205F0)->DeletingDestructor(1);
    if ((void*)AccountPrivacySetting_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountPrivacySetting_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20600)
        ((Deletable_1410EF3A0*)g_0000000141D20600)->DeletingDestructor(1);
    if ((void*)AccountInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountInfo_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20678)
        ((Deletable_1410EF3A0*)g_0000000141D20678)->DeletingDestructor(1);
    if ((void*)RestrictionStatus_reflection_)
        ((Deletable_1410EF3A0*)((void*)RestrictionStatus_reflection_))->DeletingDestructor(1);
    if (g_0000000141D206C8)
        ((Deletable_1410EF3A0*)g_0000000141D206C8)->DeletingDestructor(1);
    if ((void*)AccountPlatformRestrictionInfo_reflection_)
        ((Deletable_1410EF3A0*)((void*)AccountPlatformRestrictionInfo_reflection_))->DeletingDestructor(1);
}
