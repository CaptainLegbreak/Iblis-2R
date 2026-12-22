struct Object_140D75A90
{
    virtual ~Object_140D75A90();
};

extern Object_140D75A90* UserReportV4_default_instance_;   // 0x0000000141DEB8E0
extern void* UserReportV4_reflection_;   // 0x0000000141F64DA8

// 0x0000000140D75A90
void sub_0000000140D75A90()
{
    delete UserReportV4_default_instance_;
    delete (Object_140D75A90*)UserReportV4_reflection_;
}
