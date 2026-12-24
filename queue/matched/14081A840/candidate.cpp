// Blizzard::Telemetry::LogMessageOptions::New, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogMessageOptions* LogMessageOptions_default_instance_;   // 0x0000000141DEA148
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::LogMessageOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  grok_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  is_json_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::LogMessageOptions::LogMessageOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.LogMessageOptions)
}

IBLIS_SHDTOR void Blizzard::Telemetry::LogMessageOptions::SharedDtor() {
  if (grok_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete grok_;
  }
  if (this != LogMessageOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::LogMessageOptions::~LogMessageOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.LogMessageOptions)
  SharedDtor();
}

// 0x000000014081A840
Blizzard::Telemetry::LogMessageOptions* Blizzard::Telemetry::LogMessageOptions::New() const {
  return new LogMessageOptions;
}
