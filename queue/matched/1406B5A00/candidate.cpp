// RepeatedPtrField<Blizzard::Telemetry::Fenway::Client::StatEntry>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { class StatEntry; }}}}
namespace google {
namespace protobuf {
template <> ::Blizzard::Telemetry::Fenway::Client::StatEntry* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::StatEntry>::Add();   // 0x00000001406B5A00
}  // namespace protobuf
}  // namespace google

#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static StatEntry* StatEntry_default_instance_;   // 0x0000000141CEDCA0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::StatEntry::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = 0u;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = GOOGLE_LONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::StatEntry::StatEntry()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.StatEntry)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::StatEntry::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != StatEntry_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::StatEntry::~StatEntry() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.StatEntry)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001406B5A00
template <> ::Blizzard::Telemetry::Fenway::Client::StatEntry* RepeatedPtrField< ::Blizzard::Telemetry::Fenway::Client::StatEntry>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
