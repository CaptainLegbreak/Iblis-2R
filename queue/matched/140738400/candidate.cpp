// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::New, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static KeybindingsUpdated_KeybindingCommand* KeybindingsUpdated_KeybindingCommand_default_instance_;   // 0x0000000141DDCDE8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  command_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  command_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  old_value_ = 0u;
  new_value_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::KeybindingsUpdated_KeybindingCommand()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SharedDtor() {
  if (command_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete command_name_;
  }
  if (command_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete command_type_;
  }
  if (this != KeybindingsUpdated_KeybindingCommand_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::~KeybindingsUpdated_KeybindingCommand() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand)
  SharedDtor();
}

// 0x0000000140738400
Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand* Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::New() const {
  return new KeybindingsUpdated_KeybindingCommand;
}
