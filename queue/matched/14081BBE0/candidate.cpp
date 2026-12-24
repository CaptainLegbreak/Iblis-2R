// Blizzard::Telemetry::LogFieldOptions::New, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogFieldOptions* LogFieldOptions_default_instance_;   // 0x0000000141DEA168
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::LogFieldOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  syslog_field_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::LogFieldOptions::LogFieldOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.LogFieldOptions)
}

IBLIS_SHDTOR void Blizzard::Telemetry::LogFieldOptions::SharedDtor() {
  if (syslog_field_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete syslog_field_;
  }
  if (this != LogFieldOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::LogFieldOptions::~LogFieldOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.LogFieldOptions)
  SharedDtor();
}

// 0x000000014081BBE0
Blizzard::Telemetry::LogFieldOptions* Blizzard::Telemetry::LogFieldOptions::New() const {
  return new LogFieldOptions;
}
