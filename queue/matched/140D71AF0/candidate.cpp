// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::Clear, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

// common_skill_state.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::Skill::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    skill_type_ = 0;
    skill_level_ = GOOGLE_LONGLONG(0);
    if (has_skill_name()) {
      if (skill_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        skill_name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000140D71AF0
void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::Clear() {
  if (has_updated_skill()) {
    if (updated_skill_ != NULL) updated_skill_->::Blizzard::Telemetry::Fenway::Client::Skill::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
