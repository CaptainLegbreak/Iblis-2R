// Blizzard::Telemetry::MessageOptions::New, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MessageOptions* MessageOptions_default_instance_;   // 0x0000000141DEA288
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::MessageOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  realtime_ = false;
  longterm_ = false;
  metric_set_ = false;
  metric_ = false;
  entity_time_series_ = false;
  logging_ = false;
  attribution_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  crm_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::MessageOptions::MessageOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.MessageOptions)
}

IBLIS_SHDTOR void Blizzard::Telemetry::MessageOptions::SharedDtor() {
  if (attribution_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete attribution_;
  }
  if (crm_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete crm_;
  }
  if (this != MessageOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::MessageOptions::~MessageOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.MessageOptions)
  SharedDtor();
}

// 0x0000000140819AD0
Blizzard::Telemetry::MessageOptions* Blizzard::Telemetry::MessageOptions::New() const {
  return new MessageOptions;
}
