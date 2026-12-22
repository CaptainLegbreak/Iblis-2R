// Blizzard::Telemetry::Fenway::Client::AudioSettings::Clear, as protoc wrote it in settings_game_audio.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_audio.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074A380
void Blizzard::Telemetry::Fenway::Client::AudioSettings::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<AudioSettings*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(sound_volume_, music_volume_);
    ZR_(npc_speech_mode_, sfx_ui_volume_);
    if (has_language()) {
      if (language_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        language_->clear();
      }
    }
  }
  if (_has_bits_[8 / 32] & 65280) {
    ZR_(sfx_items_volume_, sfx_ambient_environment_volume_);
  }
  ZR_(sfx_combat_master_volume_, sfx_combat_gore_volume_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
