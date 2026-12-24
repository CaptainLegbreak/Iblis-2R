// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::Clear, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406C8790
void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<KeybindingsUpdated_KeybindingCommand*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 15) {
    ZR_(old_value_, new_value_);
    if (has_command_name()) {
      if (command_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        command_name_->clear();
      }
    }
    if (has_command_type()) {
      if (command_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        command_type_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
