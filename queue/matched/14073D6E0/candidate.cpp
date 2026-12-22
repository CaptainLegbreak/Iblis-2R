// Blizzard::Telemetry::Fenway::Client::CharacterDetails::~CharacterDetails, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CharacterDetails::SharedDtor() {
  if (character_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete character_id_;
  }
  if (character_class_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete character_class_;
  }
  if (character_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete character_name_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CharacterDetails::~CharacterDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::CharacterDetails::CharacterDetails() {}

// 0x000000014073D6E0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::CharacterDetails
