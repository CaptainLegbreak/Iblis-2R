// Blizzard::Telemetry::LogFieldOptions::~LogFieldOptions, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogFieldOptions* LogFieldOptions_default_instance_;   // 0x0000000141DEA168
}  // namespace Telemetry
}  // namespace Blizzard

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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::LogFieldOptions::LogFieldOptions() {}

// 0x000000014081BAF0 thunk vdtor:Blizzard::Telemetry::LogFieldOptions
