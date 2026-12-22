// Blizzard::Telemetry::Fenway::Client::GameClientClosed::Clear, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// client_game_closed.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GameClientClosed_ClosingContext*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 7) {
    ZR_(closed_at_, duration_open_ms_);
    if (has_location_closed_from()) {
      if (location_closed_from_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        location_closed_from_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001407152B0
void Blizzard::Telemetry::Fenway::Client::GameClientClosed::Clear() {
  if (_has_bits_[0 / 32] & 255) {
    if (has_closing_context()) {
      if (closing_context_ != NULL) closing_context_->::Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::Clear();
    }
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_cpu_details()) {
      if (cpu_details_ != NULL) cpu_details_->::Blizzard::Telemetry::Fenway::Client::CpuDetails::Clear();
    }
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
  }
  if (_has_bits_[8 / 32] & 7936) {
    if (has_gameplay_settings()) {
      if (gameplay_settings_ != NULL) gameplay_settings_->::Blizzard::Telemetry::Fenway::Client::GameplaySettings::Clear();
    }
    if (has_global_game_creation_settings()) {
      if (global_game_creation_settings_ != NULL) global_game_creation_settings_->::Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::Clear();
    }
    if (has_graphics_settings()) {
      if (graphics_settings_ != NULL) graphics_settings_->::Blizzard::Telemetry::Fenway::Client::GraphicsSettings::Clear();
    }
    if (has_online_game_creation_settings()) {
      if (online_game_creation_settings_ != NULL) online_game_creation_settings_->::Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::Clear();
    }
    if (has_ui_settings()) {
      if (ui_settings_ != NULL) ui_settings_->::Blizzard::Telemetry::Fenway::Client::UISettings::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
