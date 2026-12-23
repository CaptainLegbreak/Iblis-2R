// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411C31E0
{
    virtual ~Deletable_00000001411C31E0();
};

extern Deletable_00000001411C31E0* g_0000000141E0FB68;   // 0x0000000141E0FB68
extern Deletable_00000001411C31E0* ProcessTaskRequest_reflection_;   // 0x0000000141F66938
extern Deletable_00000001411C31E0* g_0000000141E0FB60;   // 0x0000000141E0FB60
extern Deletable_00000001411C31E0* ProcessTaskResponse_reflection_;   // 0x0000000141F66950
extern Deletable_00000001411C31E0* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141E0FB58
extern Deletable_00000001411C31E0* GetAllValuesForAttributeRequest_reflection_;   // 0x0000000141F66928
extern Deletable_00000001411C31E0* g_0000000141E0FB70;   // 0x0000000141E0FB70
extern Deletable_00000001411C31E0* GetAllValuesForAttributeResponse_reflection_;   // 0x0000000141F66920

// 0x00000001411C31E0
void sub_00000001411C31E0()
{
    delete g_0000000141E0FB68;
    delete ProcessTaskRequest_reflection_;
    delete g_0000000141E0FB60;
    delete ProcessTaskResponse_reflection_;
    delete GetAllValuesForAttributeRequest_default_instance_;
    delete GetAllValuesForAttributeRequest_reflection_;
    delete g_0000000141E0FB70;
    delete GetAllValuesForAttributeResponse_reflection_;
}
