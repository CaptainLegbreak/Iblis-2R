// Blizzard::Telemetry::Fenway::Client::GameContext::Clear, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

// common_game_context.pb.cc, inlined here by link-time code generation
__forceinline void Blizzard::Telemetry::Fenway::Client::Level::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    id_ = 0u;
    if (has_name()) {
      if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        name_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014073F9D0
void Blizzard::Telemetry::Fenway::Client::GameContext::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GameContext*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(is_expansion_, completing_act_);
    if (has_game_type()) {
      if (game_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        game_type_->clear();
      }
    }
    if (has_game_difficulty()) {
      if (game_difficulty_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        game_difficulty_->clear();
      }
    }
    if (has_preset_name()) {
      if (preset_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        preset_name_->clear();
      }
    }
  }
  if (_has_bits_[8 / 32] & 16128) {
    ZR_(player_x_, player_y_);
    ZR_(game_seed_, game_version_);
    if (has_current_level()) {
      if (current_level_ != NULL) current_level_->::Blizzard::Telemetry::Fenway::Client::Level::Clear();
    }
    if (has_biome_name()) {
      if (biome_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        biome_name_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
