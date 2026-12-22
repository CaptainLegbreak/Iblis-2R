struct Object140128690
{
    char pad000[0xA8];
    void* pAttachment;                      // 0xA8
    char padB0[0x74];
    unsigned int nFlags124;                 // 0x124
    unsigned int nFlags128;                 // 0x128
};

struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
void sub_00000001401300B0(Object140128690* pObject,float delta);   // 0x00000001401300B0
// Modern callback receives and forwards actual float delta in XMM1.

inline void MarkDead(Object140128690*u){if(u)u->nFlags124|=0x10000;}
inline void FreeLight(Object140128690*u){if(u&&u->pAttachment){sub_0000000140098090((Light_140097E80*)u->pAttachment);u->pAttachment=nullptr;}}
// Non-original direct modern finished-flag view replaces classic animation-cycle calculation; exact observed one flag read.
// Full primary Client/UNIT/Missile.cpp2801. Restores actual if(finished){mark/free}else{Common} arm; old best inverted this behavior. Both modern inputs retained.
// 0x1401196D0
void sub_00000001401196D0(Object140128690*u,float delta){if(u&&(u->nFlags128&0x8000000)){MarkDead(u);FreeLight(u);}else{sub_00000001401300B0(u,delta);}}
