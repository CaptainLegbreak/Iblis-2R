// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412A4480
{
    virtual ~Deletable_00000001412A4480();
};

extern Deletable_00000001412A4480* Invitation_default_instance_;   // 0x0000000141E10488
extern Deletable_00000001412A4480* Invitation_reflection_;   // 0x0000000141F67CC0
extern Deletable_00000001412A4480* InvitationParams_default_instance_;   // 0x0000000141E10480
extern Deletable_00000001412A4480* InvitationParams_reflection_;   // 0x0000000141F67CE0

// 0x00000001412A4480
void sub_00000001412A4480()
{
    delete Invitation_default_instance_;
    delete Invitation_reflection_;
    delete InvitationParams_default_instance_;
    delete InvitationParams_reflection_;
}
