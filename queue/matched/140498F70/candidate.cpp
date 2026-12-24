// Blizzard::Telemetry::Fenway::Client::CharacterConverted::mutable_character_details, as protoc wrote it in frontend_character_converted.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_CharacterConverted_character_details
#include "frontend_character_converted.pb.h"
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CharacterDetails* CharacterDetails_default_instance_;   // 0x0000000141CEDBF8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CharacterDetails::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  character_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  character_class_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  is_online_ = false;
  is_hardcore_ = false;
  character_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CharacterDetails::CharacterDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
}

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
  if (this != CharacterDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CharacterDetails::~CharacterDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
  SharedDtor();
}

// 0x0000000140498F70
::Blizzard::Telemetry::Fenway::Client::CharacterDetails* Blizzard::Telemetry::Fenway::Client::CharacterConverted::mutable_character_details() {
  set_has_character_details();
  if (character_details_ == NULL) character_details_ = new ::Blizzard::Telemetry::Fenway::Client::CharacterDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.CharacterConverted.character_details)
  return character_details_;
}
