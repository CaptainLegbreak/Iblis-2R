// Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073D910
void Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<CharacterDetails*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(is_online_, is_hardcore_);
    if (has_character_id()) {
      if (character_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        character_id_->clear();
      }
    }
    if (has_character_class()) {
      if (character_class_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        character_class_->clear();
      }
    }
    if (has_character_name()) {
      if (character_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        character_name_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
