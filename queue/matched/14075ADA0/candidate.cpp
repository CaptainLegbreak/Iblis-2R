// RepeatedPtrField<Blizzard::Telemetry::Fenway::Client::Skill>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class Skill; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::Skill* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Skill>::Add();   // 0x000000014075ADA0
}  // namespace protobuf
}  // namespace google

#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Skill* Skill_default_instance_;   // 0x0000000141DDCEB8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::Skill::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  skill_type_ = 0;
  skill_level_ = GOOGLE_LONGLONG(0);
  skill_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::Skill::Skill()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.Skill)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::Skill::SharedDtor() {
  if (skill_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete skill_name_;
  }
  if (this != Skill_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::Skill::~Skill() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.Skill)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014075ADA0
template <> ::Blizzard::Telemetry::Fenway::Client::Skill* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::Skill>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
