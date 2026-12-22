// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::~KeybindingsUpdated_KeybindingCommand, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::SharedDtor() {
  if (command_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete command_name_;
  }
  if (command_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete command_type_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::~KeybindingsUpdated_KeybindingCommand() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.KeybindingsUpdated.KeybindingCommand)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::KeybindingsUpdated_KeybindingCommand() {}

// 0x00000001407382B0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand
