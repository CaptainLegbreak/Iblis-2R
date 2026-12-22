// Blizzard::Telemetry::Fenway::Client::UserReportV4::Clear, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#define IBLIS_LOCAL
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D762E0
void Blizzard::Telemetry::Fenway::Client::UserReportV4::Clear() {
  if (_has_bits_[0 / 32] & 191) {
    if (has_category()) {
      if (category_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        category_->clear();
      }
    }
    if (has_description()) {
      if (description_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        description_->clear();
      }
    }
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_character_details()) {
      if (character_details_ != NULL) character_details_->::Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
    if (has_skill_state()) {
      if (skill_state_ != NULL) skill_state_->::Blizzard::Telemetry::Fenway::Client::SkillState::Clear();
    }
    if (has_cpu_details()) {
      if (cpu_details_ != NULL) cpu_details_->::Blizzard::Telemetry::Fenway::Client::CpuDetails::Clear();
    }
  }
  if (_has_bits_[8 / 32] & 65280) {
    if (has_gpu_details()) {
      if (gpu_details_ != NULL) gpu_details_->::Blizzard::Telemetry::Fenway::Client::GpuDetails::Clear();
    }
    if (has_memory_details()) {
      if (memory_details_ != NULL) memory_details_->::Blizzard::Telemetry::Fenway::Client::MemoryDetails::Clear();
    }
    if (has_accessibility_settings()) {
      if (accessibility_settings_ != NULL) accessibility_settings_->::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::Clear();
    }
    if (has_audio_settings()) {
      if (audio_settings_ != NULL) audio_settings_->::Blizzard::Telemetry::Fenway::Client::AudioSettings::Clear();
    }
    if (has_automap_settings()) {
      if (automap_settings_ != NULL) automap_settings_->::Blizzard::Telemetry::Fenway::Client::AutoMapSettings::Clear();
    }
    if (has_gameplay_settings()) {
      if (gameplay_settings_ != NULL) gameplay_settings_->::Blizzard::Telemetry::Fenway::Client::GameplaySettings::Clear();
    }
    if (has_graphics_settings()) {
      if (graphics_settings_ != NULL) graphics_settings_->::Blizzard::Telemetry::Fenway::Client::GraphicsSettings::Clear();
    }
    if (has_ui_settings()) {
      if (ui_settings_ != NULL) ui_settings_->::Blizzard::Telemetry::Fenway::Client::UISettings::Clear();
    }
  }
  stats_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
